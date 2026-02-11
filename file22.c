#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1) {
        // Display prompt
        printf("simplesh> ");
        fflush(stdout);

        // Read input
        if (fgets(input, MAX_INPUT, stdin) == NULL)
            break;

        // Remove newline
        input[strcspn(input, "\n")] = '\0';

        // Ignore empty input
        if (strlen(input) == 0)
            continue;

        // Exit command
        if (strcmp(input, "exit") == 0)
            break;

        // Built-in cd command
        if (strncmp(input, "cd", 2) == 0) {
            char *token = strtok(input, " ");
            char *path = strtok(NULL, " ");

            if (path == NULL) {
                chdir(getenv("HOME"));
            } else {
                if (chdir(path) != 0) {
                    perror("cd");
                }
            }
            continue;
        }

        // Parse input into arguments
        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            args[++i] = strtok(NULL, " ");
        }

        // Create child process
        pid_t pid = fork();

        if (pid == 0) {
            // Child process
            execvp(args[0], args);
            perror("exec failed");
            exit(1);
        } else {
            // Parent process
            wait(NULL);
        }
    }

    return 0;
}
