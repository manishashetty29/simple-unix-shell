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

        int background = 0;
        int i = 0;

        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            if (strcmp(args[i], "&") == 0) {
                background = 1;
                args[i] = NULL;
                break;
            }
            args[++i] = strtok(NULL, " ");
        }

        pid_t pid = fork();

        if (pid == 0) {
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
