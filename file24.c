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
    char *args[MAX_ARGS];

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

        int i = 0;
        int in_fd = -1;
        int out_fd = -1;

        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {

            if (strcmp(args[i], "<") == 0) {
                in_fd = open(strtok(NULL, " "), O_RDONLY);
                args[i] = NULL;
                break;
            }

            if (strcmp(args[i], ">") == 0) {
                out_fd = open(strtok(NULL, " "),
                              O_CREAT | O_WRONLY | O_TRUNC, 0644);
                args[i] = NULL;
                break;
            }

            if (strcmp(args[i], ">>") == 0) {
                out_fd = open(strtok(NULL, " "),
                              O_CREAT | O_WRONLY | O_APPEND, 0644);
                args[i] = NULL;
                break;
            }

            args[++i] = strtok(NULL, " ");
        }

        pid_t pid = fork();

        if (pid == 0) {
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
            wait(NULL);
        }
    }

    return 0;
}
