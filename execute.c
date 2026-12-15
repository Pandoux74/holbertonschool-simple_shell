#include "shell.h"

/**
 * execute_command - Execute a command
 * @command: Command entered by the user
 * @program_name: Name of the shell program
 *
 * Return: Nothing
 */
void execute_command(char *command, char *program_name)
{
	pid_t pid;
	char *args[2];

	args[0] = command;
	args[1] = NULL;

	pid = fork();

	if (pid == -1)
	{
		perror(program_name);
		return;
	}

	if (pid == 0)
	{
		execve(command, args, environ);
		perror(program_name);
		exit(EXIT_FAILURE);
	}

	if (waitpid(pid, NULL, 0) == -1)
		perror(program_name);
}
