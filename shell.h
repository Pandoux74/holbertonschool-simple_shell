#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

extern char **environ;

int execute_command(char *command, char *program_name,
		    char *line, int line_number);
char *get_path(void);
char *find_path(char *command);
char **tokenize(char *line);
int print_env(void);

#endif
