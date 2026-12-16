#include "shell.h"

/**
 * execute_command - Execute a single command in a child process
 * @command: Command string entered by the user
 * @program_name: Shell program name (argv[0])
 *
 * Return: exit status of the command, or -1 if fork fails
 */
int execute_command(char *command, char *program_name)
{
	pid_t pid;
	char *argv[2];
	int status;

	argv[0] = command;
	argv[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(program_name);
		return (-1);
	}

	if (pid == 0)
	{
		if (execve(argv[0], argv, environ) == -1)
		{
			fprintf(stderr, "%s: 1: %s: not found\n",
				program_name, argv[0]);
			_exit(127);
		}
	}
	else
	{
		waitpid(pid, &status, 0);
	}
	return (WEXITSTATUS(status));
}
