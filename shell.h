#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

extern char **environ;

int execute_command(char *command, char *program_name);
char *get_path(void);
char *find_path(char *command);
char **tokenize(char *line);
int print_env(void);

#endif
