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
        // Show prompt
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

        // Split input into arguments
        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            args[++i] = strtok(NULL, " ");
        }

        // Create child process
        pid_t pid = fork();

        if (pid == 0) {
            // Child executes command
            execvp(args[0], args);
            perror("exec failed");
            exit(1);
        } else {
            // Parent waits
            wait(NULL);
        }
    }

    return 0;
}
