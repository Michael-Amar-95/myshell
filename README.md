# MyShell - Simple Linux Shell Implementation

## Overview
This project implements a simple shell program written in C.  
The shell behaves similarly to a basic Linux shell and allows the user to execute commands interactively.

The program reads commands from the user, executes them in separate processes, and supports several built-in commands.

This project demonstrates concepts from operating systems such as:
- Process creation
- Process management
- Environment variables
- System calls
- Command parsing

---

## Features

### Interactive Shell Prompt

The shell continuously displays a prompt:
()$


The user can type a command and press ENTER to execute it.

---

### Executing Linux Commands

The shell allows the user to run standard Linux commands such as:

- ls
- cat
- sleep
- echo
- pwd

Commands are executed using a child process created with `fork()` and executed using `exec()` system calls.

All commands run in **foreground mode**, meaning the parent process waits for the child to finish before accepting the next command.

---

### Command Arguments

Commands may contain **any number of arguments**.

Example:
- ls -l /usr/bin
- cat file.txt
- sleep 5

The command is parsed using `strtok()` with a space delimiter.

---

### Searching Commands in Directories

The shell can receive **multiple directory paths as arguments when the program starts**.

Example:
./shell /usr/bin /bin /usr/local/bin


When a command is entered, the shell will search for the executable inside these directories.

This is implemented using **environment variables** (e.g., modifying `PATH`).

---

## Built-in Commands

Built-in commands are implemented directly inside the shell and **do not create a child process**.

### cd

Changes the current working directory using:
- chdir()

Important:  
Changing directories only affects the shell process itself.

---

### history

Displays the list of commands entered during the execution of the shell.

Each command should be printed together with the **PID of the process** that executed it.

The most recent command will always be:
history


---

### exit

Terminates the shell.

## Error Handling

If a system call fails, the program must print the error message using:
perror("{system_call_name} failed")


## Program Limitations

For simplicity, the shell does **not support**:

- Pipes (`|`)
- Input/Output redirection (`>`, `<`)
- Complex command parsing

Additional assumptions:

- Maximum command length: **100 characters**
- Maximum commands stored in history: **100 commands**
- File and directory names **do not contain spaces**


