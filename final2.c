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

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    signal(SIGINT, handle_sigint);

    while (1) {
        printf("simplesh> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin))
            break;

        input[strcspn(input, "\n")] = 0;
        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0)
            break;

        if (strncmp(input, "cd", 2) == 0) {
            char *path = strtok(input + 2, " ");
            if (path == NULL)
                chdir(getenv("HOME"));
            else if (chdir(path) != 0)
                perror("cd");
            continue;
        }

        int background = 0;
        if (input[strlen(input) - 1] == '&') {
            background = 1;
            input[strlen(input) - 1] = '\0';
        }

        /* PIPE HANDLING */
        char *pipe_pos = strchr(input, '|');
        if (pipe_pos) {
            *pipe_pos = '\0';
            char *cmd1 = input;
            char *cmd2 = pipe_pos + 1;

            char *args1[MAX_ARGS];
            char *args2[MAX_ARGS];

            int i = 0;
            args1[i] = strtok(cmd1, " ");
            while (args1[i] && i < MAX_ARGS - 1)
                args1[++i] = strtok(NULL, " ");

            i = 0;
            args2[i] = strtok(cmd2, " ");
            while (args2[i] && i < MAX_ARGS - 1)
                args2[++i] = strtok(NULL, " ");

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

        /* REDIRECTION HANDLING */
        int in_fd = -1, out_fd = -1;
        int argc = 0;

        char *token = strtok(input, " ");
        while (token && argc < MAX_ARGS - 1) {
            if (strcmp(token, "<") == 0) {
                token = strtok(NULL, " ");
                in_fd = open(token, O_RDONLY);
            } else if (strcmp(token, ">") == 0) {
                token = strtok(NULL, " ");
                out_fd = open(token, O_CREAT | O_WRONLY | O_TRUNC, 0644);
            } else if (strcmp(token, ">>") == 0) {
                token = strtok(NULL, " ");
                out_fd = open(token, O_CREAT | O_WRONLY | O_APPEND, 0644);
            } else {
                args[argc++] = token;
            }
            token = strtok(NULL, " ");
        }
        args[argc] = NULL;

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
