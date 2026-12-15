
# hsh - Simple Shell

A simple UNIX command interpreter written in C as part of the Holberton School curriculum.

This project aims to reproduce the basic behavior of a UNIX shell while learning about process management, system calls and command execution.

**Project status: In development**

## Features

Planned features:

- Display a prompt and wait for the user to enter a command.
- Execute commands given with their full path (e.g. `/bin/ls`).
- Support interactive and non-interactive modes.
- Handle the end of input (Ctrl+D).

## Requirements

- Ubuntu 20.04 LTS.
- Compilation with GCC using the following flags:
  `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Betty coding and documentation style.
- No memory leaks.
- No more than 5 functions per file.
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

Compile the program once the source files are available:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Launch the shell:

```bash
./hsh
```

### Interactive Mode

Expected example:

```bash
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($)
```

Press `Ctrl+D` to exit the shell.

### Non-Interactive Mode

Expected example:

```bash
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
```

## Output and Errors

The expected behavior of `hsh` is to reproduce the output and error messages of `/bin/sh` for supported commands.

The program name displayed in error messages must correspond to the name used to launch the shell (`argv[0]`).

### Example

```bash
$ echo "qwerty" | /bin/sh
/bin/sh: 1: qwerty: not found
```

Expected output with our shell:

```bash
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## How It Works

The Simple Shell is designed to follow these steps:

1. Display a prompt in interactive mode.
2. Read the command entered by the user.
3. Parse the input to identify the command.
4. Create a child process using `fork()`.
5. Execute the command using `execve()`.
6. Wait for the child process to finish using `wait()`
   or `waitpid()`.
7. Handle errors and release allocated memory.
8. Repeat the process until the end of input (EOF).

## Files

### Documentation Files

| File | Description |
| --- | --- |
| `README.md` | Project description and documentation. |
| `AUTHORS` | List of project contributors. |
| `man_1_simple_shell` | Manual page for the Simple Shell. |

### Planned Source Files

| File | Description |
| --- | --- |
| `main.c` | Entry point and main shell loop. |
| `shell.h` | Header file containing function prototypes and libraries. |
| `input.c` | Reads and processes user input. |
| `execute.c` | Creates child processes and executes commands. |
| `parser.c` | Parses and separates commands and arguments. |
| `errors.c` | Handles error messages. |
| `utils.c` | Contains auxiliary functions. |

## Man Page

To access the manual page of the Simple Shell, run:

```bash
man ./man_1_simple_shell
```

## Limitations

The Simple Shell is an educational project designed to reproduce
the basic behavior of a UNIX shell.

The following features are currently outside the planned scope:

- Pipes (`|`) between commands.
- Input and output redirections (`<`, `>`, `>>`).
- Logical operators (`&&`, `||`).
- Background process execution (`&`).
- Command history and autocompletion.
- Advanced shell scripting.
- Wildcard expansion.

These limitations may change during development.

## Resources

- [Unix Shell](https://en.wikipedia.org/wiki/Unix_shell)
- [Linux Manual Pages](https://man7.org/linux/man-pages/)
- [GNU C Library](https://www.gnu.org/software/libc/manual/)
- [Betty Coding Style](https://github.com/holbertonschool/Betty)

## Authors

- [Océane Marcellin](https://github.com/Pandoux74)
- [David Bochet](https://github.com/15627-spec)
