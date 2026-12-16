
#include "shell.h"

/**
 * trim_command - Remove leading and trailing whitespace
 * @line: Command string
 *
 * Return: Trimmed command
 */
static char *trim_command(char *line)
{
	char *command;
	size_t end;

	command = line;
	while (*command == ' ' || *command == '\t' || *command == '\n')
		command++;

	end = strlen(command);
	while (end > 0 && strchr(" \t\n", command[end - 1]))
		command[--end] = '\0';

	return (command);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char *command;
	size_t len = 0;
	int status = 0, line_number = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		if (getline(&line, &len, stdin) == -1)
			break;

		line_number++;
		command = trim_command(line);
		if (*command == '\0')
			continue;

		if (strcmp(command, "exit") == 0)
			break;

		if (strcmp(command, "env") == 0)
		{
			status = print_env();
			fflush(stdout);
		}
		else
			status = execute_command(command, argv[0],
						 line, line_number);
	}

	free(line);
	return (status);
}
