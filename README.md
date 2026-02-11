# Simple Unix Shell with Menu-Based TUI

##  Project Overview

This project implements a **Simple Unix Shell** using the C programming language.  
It allows users to execute Linux commands, navigate directories, manage processes, and perform input/output redirection.

The shell supports advanced features such as:

- Piping between commands
- Background process execution
- Signal handling (Ctrl + C)
- Menu-based Text User Interface (TUI)

This project demonstrates core Operating System concepts and system-level programming.

##  Objectives

- To understand how a Unix shell works internally
- To implement process creation using `fork()`
- To execute commands using `execvp()`
- To implement input and output redirection
- To support piping between commands
- To enable background execution
- To handle system signals like `SIGINT`
- To design a menu-driven Text User Interface (TUI)

##  Features with Explanation

###  Basic Command Execution
The shell executes standard Linux commands using `fork()` and `execvp()`.

Examples:
- `ls`
- `pwd`
- `whoami`
- `date`
- `cat`
- `sleep`

###  Directory Navigation
Implements built-in `cd` command using `chdir()` system call.

Example:
```bash
cd /home
cd
cd
```

###  Input Redirection (`<`)
Redirects input from a file to a command.

Example:
```bash
wc -l < file.txt
```

###  Output Redirection (`>` and `>>`)
Redirects output of a command into a file.

- `>` overwrites the file  
- `>>` appends to the file  

Example:
```bash
ls > output.txt
echo hello >> output.txt
```

###  Piping (`|`)
Allows the output of one command to be used as the input of another command.

Example:
```bash
ls | wc -l
cat file.txt | grep word
```

###  Background Execution (`&`)
Runs a command in the background without blocking the shell.

Example:
```bash
sleep 10 &
```

###  Signal Handling
Handles `Ctrl + C (SIGINT)` so the shell continues running safely.

###  Menu-Based TUI
The program starts with a simple menu interface:

```
1. Start Shell
2. Project Information
3. Exit
```

This improves usability and organizes the program flow.

---

##  Technologies Used

- C Programming Language  
- GCC Compiler  
- Linux (Debian Environment)  
- VMware Workstation  
- Git & GitHub  

---

##  System Calls Used

- `fork()` – Creates a new process  
- `execvp()` – Executes commands  
- `wait()` – Waits for child process  
- `pipe()` – Creates communication channel  
- `dup2()` – Redirects input/output  
- `open()` – Opens files for redirection  
- `chdir()` – Changes directory  
- `signal()` – Handles interrupts  

---

##  Project Structure

```
shell_tui.c   → Final shell implementation with TUI  
README.md     → Project documentation  
```

---

##  Compilation and Execution

### Compile
```bash
gcc shell_tui.c -o simplesh
```

### Run
```bash
./simplesh
```

---

##  Sample Execution

```bash
date
whoami
pwd
ls
cd /
pwd
ls > files.txt
cat files.txt
echo hello >> files.txt
wc -l < files.txt
ls | wc -l
sleep 10 &
```

---

##  Learning Outcomes

- Understanding Unix Shell Architecture  
- Process management using system calls  
- File descriptor manipulation  
- Inter-process communication using pipes  
- Signal handling in Linux  
- Building a menu-driven interface in C  

---

##  Author

Manisha R Shetty  
Final Year – Information Science & Engineering  

---

##  Conclusion

This project demonstrates the implementation of a Simple Unix Shell using C programming.  
It strengthens understanding of operating system concepts such as process creation, command execution, redirection, piping, background execution, and signal handling.



