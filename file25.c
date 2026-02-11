#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main() {
    char input[MAX_INPUT];
    char *args1[MAX_ARGS];
    char *args2[MAX_ARGS];

    while (1) {
        printf("simplesh> ");
        fflush(stdout);

        if (fgets(input, MAX_INPUT, stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0)
            break;

        // Built-in cd
        if (strncmp(input, "cd", 2) == 0) {
            char *token = strtok(input, " ");
            char *path = strtok(NULL, " ");

            if (path == NULL)
                chdir(getenv("HOME"));
            else if (chdir(path) != 0)
                perror("cd");

            continue;
        }

        // Check for pipe
        char *pipe_pos = strchr(input, '|');

        if (pipe_pos != NULL) {
            *pipe_pos = '\0';
            char *cmd1 = input;
            char *cmd2 = pipe_pos + 1;

            // Parse first command
            int i = 0;
            args1[i] = strtok(cmd1, " ");
            while (args1[i] != NULL)
                args1[++i] = strtok(NULL, " ");

            // Parse second command
            i = 0;
            args2[i] = strtok(cmd2, " ");
            while (args2[i] != NULL)
                args2[++i] = strtok(NULL, " ");

            int fd[2];
            pipe(fd);

            pid_t p1 = fork();
            if (p1 == 0) {
                dup2(fd[1], STDOUT_FILENO);
                close(fd[0]);
                close(fd[1]);
                execvp(args1[0], args1);
                perror("exec failed");
                exit(1);
            }

            pid_t p2 = fork();
            if (p2 == 0) {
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
        } else {
            // Normal command
            int i = 0;
            char *args[MAX_ARGS];
            args[i] = strtok(input, " ");
            while (args[i] != NULL)
                args[++i] = strtok(NULL, " ");

            pid_t pid = fork();
            if (pid == 0) {
                execvp(args[0], args);
                perror("exec failed");
                exit(1);
            } else {
                wait(NULL);
            }
        }
    }

    return 0;
}
