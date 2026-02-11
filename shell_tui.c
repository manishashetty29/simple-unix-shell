#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

/* ANSI Colors */
#define RESET   "\033[0m"
#define CYAN    "\033[1;36m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define RED     "\033[1;31m"

/* Handle Ctrl+C */
void handle_sigint(int sig) {
    write(STDOUT_FILENO, "\n", 1);
}

/* ================= SHELL CORE ================= */
void start_shell() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    signal(SIGINT, handle_sigint);

    while (1) {
        printf(GREEN "[simplesh]$ " RESET);
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin))
            break;

        input[strcspn(input, "\n")] = 0;
        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0)
            break;

        /* Built-in cd */
        if (strncmp(input, "cd", 2) == 0) {
            char *path = strtok(input + 2, " ");
            if (!path)
                chdir(getenv("HOME"));
            else if (chdir(path) != 0)
                perror("cd");
            continue;
        }

        /* Background execution */
        int background = 0;
        if (input[strlen(input) - 1] == '&') {
            background = 1;
            input[strlen(input) - 1] = '\0';
        }

        /* PIPE */
        char *pipe_pos = strchr(input, '|');
        if (pipe_pos) {
            *pipe_pos = '\0';
            char *cmd1 = input;
            char *cmd2 = pipe_pos + 1;

            char *args1[MAX_ARGS], *args2[MAX_ARGS];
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
                perror("exec");
                exit(1);
            }

            if (fork() == 0) {
                dup2(fd[0], STDIN_FILENO);
                close(fd[1]);
                close(fd[0]);
                execvp(args2[0], args2);
                perror("exec");
                exit(1);
            }

            close(fd[0]);
            close(fd[1]);
            wait(NULL);
            wait(NULL);
            continue;
        }

        /* REDIRECTION */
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
            if (in_fd != -1) { dup2(in_fd, STDIN_FILENO); close(in_fd); }
            if (out_fd != -1) { dup2(out_fd, STDOUT_FILENO); close(out_fd); }
            execvp(args[0], args);
            perror("exec");
            exit(1);
        } else {
            if (!background)
                wait(NULL);
        }
    }
}

/* ================= MENU TUI ================= */
int main() {
    int choice;

    while (1) {
        system("clear");

        printf(CYAN);
        printf("╔══════════════════════════════════════╗\n");
        printf("║            SIMPLE SHELL              ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf(RESET);

        printf(GREEN  "[1] Start Shell\n" RESET);
        printf(YELLOW "[2] Project Information\n" RESET);
        printf(RED    "[3] Exit\n" RESET);

        printf("\nEnter choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                start_shell();
                break;

            case 2:
                printf("\n");
                printf("This project implements a Simple Unix Shell using the C programming language.\n");
                printf("It allows users to execute Linux commands, navigate directories,\n");
                printf("manage processes, and perform input/output redirection.\n");
                printf("The shell supports features such as piping, background execution,\n");
                printf("and signal handling.\n");
                printf("A menu-based Text User Interface (TUI) is included to make the shell\n");
                printf("easy to use and understand.\n");
                printf("\nPress Enter to return to menu...");
                getchar();
                break;

            case 3:
                printf("\nExiting program...\n");
                exit(0);

            default:
                printf("\nInvalid choice!\n");
                sleep(1);
        }
    }
}
