#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

void handle_sigint(int sig) {
    write(STDOUT_FILENO, "\n", 1);
}

void parse_args(char *cmd, char **args) {
    int i = 0;
    args[i] = strtok(cmd, " ");
    while (args[i] != NULL && i < MAX_ARGS - 1)
        args[++i] = strtok(NULL, " ");
}

int main() {
    char input[MAX_INPUT];
    char *args1[MAX_ARGS];
    char *args2[MAX_ARGS];

    signal(SIGINT, handle_sigint);

    while (1) {
        printf("simplesh> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin))
            break;

        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0)
            break;

        if (strncmp(input, "cd", 2) == 0) {
            char *path = strtok(input + 2, " ");
            if (path == NULL)
                chdir(getenv("HOME"));
            else
                chdir(path);
            continue;
        }

        int background = 0;
        if (input[strlen(input) - 1] == '&') {
            background = 1;
            input[strlen(input) - 1] = '\0';
        }

        char *pipe_pos = strchr(input, '|');

        if (pipe_pos) {
            *pipe_pos = '\0';
            char *cmd1 = input;
            char *cmd2 = pipe_pos + 1;

            parse_args(cmd1, args1);
            parse_args(cmd2, args2);

            int fd[2];
            pipe(fd);

            if (fork() == 0) {
                dup2(fd[1], STDOUT_FILENO);
                close(fd[0]);
                close(fd[1]);
                execvp(args1[0], args1);
                perror("exec failed");
                exit(1);
            }

            if (fork() == 0) {
                dup2(fd[0], STDIN_FILENO);
                close(fd[1]);
                close(fd[0]);
                execvp(args2[0], args2);
                perror("exec failed");
                exit(1);
            }

            close(fd[0]);
            close(fd[1]);
            wait(NULL);
            wait(NULL);
            continue;
        }

        int in_fd = -1, out_fd = -1;
        char *args[MAX_ARGS];
        int i = 0;

        args[i] = strtok(input, " ");
        while (args[i]) {
            if (strcmp(args[i], "<") == 0)
                in_fd = open(strtok(NULL, " "), O_RDONLY);
            else if (strcmp(args[i], ">") == 0)
                out_fd = open(strtok(NULL, " "), O_CREAT | O_WRONLY | O_TRUNC, 0644);
            else if (strcmp(args[i], ">>") == 0)
                out_fd = open(strtok(NULL, " "), O_CREAT | O_WRONLY | O_APPEND, 0644);
            else
                args[++i] = args[i];
            args[i] = strtok(NULL, " ");
        }

        pid_t pid = fork();

        if (pid == 0) {
            signal(SIGINT, SIG_DFL);
            if (in_fd != -1) {
                dup2(in_fd, STDIN_FILENO);
                close(in_fd);
            }
            if (out_fd != -1) {
                dup2(out_fd, STDOUT_FILENO);
                close(out_fd);
            }
            execvp(args[0], args);
            perror("exec failed");
            exit(1);
        } else {
            if (!background)
                wait(NULL);
        }
    }
    return 0;
}
