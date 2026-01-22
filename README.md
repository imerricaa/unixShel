# UNIX-LIKE COMMAND SHELL 
Custom Command-Line Interpreter

A lightweight shell written in C for the COMP213 Operating Systems course.

## Features Implemented

- Interactive prompt: `shell> `
- Batch file support with line echoing
- Concurrent execution of semicolon-separated commands using `fork()`, `execvp()`, `waitpid()`
- Built-in `quit` command
- Robust whitespace trimming and input cleaning
- Graceful exit after all children finish

## How to Build and Run

```bash
# Compile the shell
gcc -Wall -o shell shell.c

# Or use the Makefile (recommended)
make

# Run in interactive mode
./shell

# Run in batch mode (example)
./shell commands.txt
