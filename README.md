# hsh - Simple Shell

hsh is a simple UNIX shell written in C, designed to mimic the behavior of `/bin/sh`,
it reads commands typed by the user and runs said commands then it displays the results for the user.

## Features

- Displays a prompt and waits for the user to type a command
- Runs commands given with their full path (e.g. `/bin/ls`)
- Works in interactive and non-interactive mode
- Handles the end of the input (Ctrl+D)

### Requirements

- Ubuntu 20.04 LTS
- Compiled with gcc using -Wall -Werror -Wextra -pedantic -std=gnu89
- Betty style (checked with betty-style.pl and betty-doc.pl)
- No memory leaks
- No more than 5 functions per file
- Header files include-guarded
- Files end with a new line

#### Installation

Repo and compilation ; 

    git clone https://github.com/Pandoux74/holbertonschool-simple_shell.git
    cd holbertonschool-simple_shell
    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

Usage
##### Usage

Launch the shell:

    ./hsh

Interactive mode:

    $ ./hsh
    ($) /bin/ls
    hsh main.c shell.c
    ($) exit
    $

Non-interactive mode:

    $ echo "/bin/ls" | ./hsh
    hsh main.c shell.c

###### Output and Errors

hsh produces the same output and the same error messages as `/bin/sh`. The only difference is the program name in error messages, which is the name used to launch hsh (`argv[0]`).

Example:

    $ echo "qwerty" | /bin/sh
    /bin/sh: 1: qwerty: not found
    $ echo "qwerty" | ./hsh
    ./hsh: 1: qwerty: not found

How It Works
<!-- À faire quand le code est terminé -->

Files
<!-- Chaque fichier du projet et son rôle (à faire quand le code est terminé) -->

Man Page
<!-- Comment l'ouvrir -->

Limitations
<!-- À faire quand le code est terminé -->

Resources
<!-- Liens -->

Authors
<!-- Les deux noms -->
