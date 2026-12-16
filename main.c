#include "shell.h"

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
	ssize_t nread;
	int status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
			break;

		command = line + strspn(line, " \t\n");
		if (*command == '\0')
			continue;

		command[strlen(command) -
			strspn(command + strlen(command), " \t\n")] = '\0';

		while (strlen(command) > 0 &&
		       strchr(" \t\n", command[strlen(command) - 1]))
			command[strlen(command) - 1] = '\0';

		if (strcmp(command, "exit") == 0)
			break;

		status = execute_command(command, argv[0]);
	}

	free(line);
	return (status);
}
