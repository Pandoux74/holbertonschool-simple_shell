
# hsh - Simple Shell

A simple UNIX command interpreter written in C as part of the Holberton School curriculum.

This project aims to reproduce the basic behavior of a UNIX shell while learning about process management, system calls, memory management and command execution.

**Project status: Implemented - Final validation pending**

## Features

- Display a prompt and wait for user input.
- Execute commands using absolute and relative paths.
- Execute commands using the PATH environment variable.
- Handle commands with multiple arguments.
- Support interactive and non-interactive modes.
- Handle the end of input (Ctrl+D).
- Handle empty lines, spaces and tabs.
- Support the built-in commands `exit` and `env`.
- Handle command errors and execution permissions.
- Return appropriate exit status codes.
- Display the correct line number in error messages.
- Manage dynamically allocated memory.

## Requirements

- Ubuntu 20.04 LTS.
- GCC compiler.
- Betty coding and documentation style.
- No memory leaks.
- No more than 5 functions per file.
- No more than 40 lines per function.
- All header files must be include-guarded.
- All files must end with a new line.

## Installation

Clone the repository:

```bash
git clone https://github.com/Pandoux74/holbertonschool-simple_shell.git
```

Navigate to the project directory:

```bash
cd holbertonschool-simple_shell
```

Compile the program:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Launch the shell:

```bash
./hsh
```

### Interactive Mode

```bash
$ ./hsh
#cisfun$ ls
AUTHORS README.md builtins.c execute.c hsh main.c man_1_simple_shell path.c shell.h tokenize.c
#cisfun$ echo Hello World
Hello World
#cisfun$ exit
```

Press `Ctrl+D` or enter `exit` to leave the shell.

### Non-Interactive Mode

```bash
$ echo "echo Hello World" | ./hsh
Hello World
```

Multiple commands can also be executed:

```bash
printf "ls\npwd\nexit\n" | ./hsh
```

## Built-in Commands

| Command | Description |
| --- | --- |
| `exit` | Exit the shell with the last command status. |
| `env` | Display the current environment variables. |

## PATH Management

The shell searches for executable commands in the directories listed in the PATH environment variable.

It also supports:

- Absolute paths.
- Relative paths.
- Empty PATH entries representing the current directory.
- Commands with execution permission restrictions.
- Explicit command paths when PATH is unavailable.

## Exit Status

| Status | Description |
| --- | --- |
| `0` | Successful execution. |
| `1` | General internal error. |
| `126` | Command found but cannot be executed. |
| `127` | Command not found. |

The shell also propagates the exit status returned by executed programs.

## Output and Errors

The shell aims to reproduce the behavior of `/bin/sh` for supported commands.

Error messages include the program name, the input line number and the command name.

### Command Not Found

```bash
$ echo "bonjour" | ./hsh
./hsh: 1: bonjour: not found
$ echo $?
127
```

### Multiple Commands

```bash
$ printf "echo Hello\nbonjour\nexit\n" | ./hsh
Hello
./hsh: 2: bonjour: not found
$ echo $?
127
```

### Permission Denied

```bash
$ touch test_permission
$ chmod 644 test_permission
$ echo "./test_permission" | ./hsh
./hsh: 1: ./test_permission: Permission denied
$ echo $?
126
$ rm test_permission
```

## How It Works

1. Detect whether the shell is running in interactive mode.
2. Display the prompt when necessary.
3. Read user input using `getline()`.
4. Increment the input line counter.
5. Remove unnecessary whitespace.
6. Ignore empty commands.
7. Identify built-in commands.
8. Split external commands into arguments.
9. Search for the executable using PATH when necessary.
10. Create a child process using `fork()`.
11. Execute the command using `execve()`.
12. Wait for the child process using `waitpid()`.
13. Retrieve the command exit status.
14. Handle errors and release allocated memory.
15. Repeat until `exit` or EOF.


## Flowchart

The following flowchart illustrates the main execution process of our Simple Shell.

```mermaid
flowchart TD
    A([Start]) --> B[Initialize variables]
    B --> C{Interactive mode?}
    C -->|Yes| D[Display prompt]
    C -->|No| E[Read input - getline]
    D --> E
    E --> F{EOF?}
    F -->|Yes| Z[Free input buffer]
    F -->|No| G[Increment line counter]
    G --> H[Trim whitespace]
    H --> I{Empty command?}
    I -->|Yes| C
    I -->|No| J{exit?}
    J -->|Yes| Z
    J -->|No| K{env?}
    K -->|Yes| L[Print environment]
    L --> C
    K -->|No| M[Tokenize command]
    M --> N[Resolve command path]
    N --> O{Path found?}
    O -->|No| P[Display error and free arguments]
    P --> C
    O -->|Yes| Q[Fork]
    Q -->|Child| R[Execute - execve]
    R -->|Success| Y([External program])
    R -->|Failure| S[Display error and free memory]
    S --> T([Child exit])
    Q -->|Parent| U[Wait - waitpid]
    U --> V[Retrieve exit status]
    V --> W[Free path and arguments]
    W --> C
    Z --> X([Return exit status])
```


## Files

### Source Files

| File | Description |
| --- | --- |
| `main.c` | Main shell loop and input management. |
| `shell.h` | Header file containing libraries and function prototypes. |
| `execute.c` | Process creation, command execution and error handling. |
| `path.c` | PATH retrieval and executable resolution. |
| `tokenize.c` | Command parsing and argument tokenization. |
| `builtins.c` | Built-in command implementation. |

### Documentation Files

| File | Description |
| --- | --- |
| `README.md` | Project description and documentation. |
| `AUTHORS` | List of project contributors. |
| `man_1_simple_shell` | Manual page for the Simple Shell. |

## Memory Management

The shell uses dynamic memory allocation to manage user input, command arguments and executable paths.

Allocated memory is released when it is no longer needed, including when command execution fails.

Valgrind was used to check memory management.

### Valgrind

```bash
echo "ls -la" | valgrind --leak-check=full --show-leak-kinds=all ./hsh
```

The local tests performed reported:

```text
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

## Coding Style

The project follows the Betty coding and documentation style.

To check the source files:

```bash
betty *.c *.h
```

## Man Page

To access the manual page:

```bash
man ./man_1_simple_shell
```

## Limitations

The Simple Shell is an educational project designed to reproduce the basic behavior of a UNIX shell.

The following features are not implemented:

- Pipes (`|`) between commands.
- Input and output redirections (`<`, `>`, `>>`).
- Logical operators (`&&`, `||`).
- Background process execution (`&`).
- Command history and autocompletion.
- Advanced shell scripting.
- Wildcard expansion.
- Advanced quote handling.
- Variable expansion.
- Built-in commands with advanced options.

## Resources

- [Unix Shell](https://en.wikipedia.org/wiki/Unix_shell)
- [Linux Manual Pages](https://man7.org/linux/man-pages/)
- [GNU C Library](https://www.gnu.org/software/libc/manual/)
- [Betty Coding Style](https://github.com/holbertonschool/Betty)

## Authors

- [Océane Marcellin](https://github.com/Pandoux74)
- [David Bochet](https://github.com/15627-spec)

Project developed as part of the Holberton School curriculum.
