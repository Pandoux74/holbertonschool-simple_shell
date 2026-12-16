#include "shell.h"

/**
 * get_exit_status - Retrieve the child process exit status
 * @pid: Child process ID
 *
 * Return: Exit status of the child process
 */
static int get_exit_status(pid_t pid)
{
	int status;

	if (waitpid(pid, &status, 0) == -1)
		return (1);

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));

	return (1);
}

/**
 * execute_command - Execute a command in a child process
 * @command: Command string entered by the user
 * @program_name: Shell program name (argv[0])
 *
 * Return: Exit status of the command
 */
int execute_command(char *command, char *program_name)
{
	pid_t pid;
	char *argv[2];
	char *full_path;

	full_path = find_path(command);
	if (full_path == NULL)
	{
		fprintf(stderr, "%s: 1: %s: not found\n",
			program_name, command);
		return (127);
	}

	argv[0] = command;
	argv[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(program_name);
		free(full_path);
		return (1);
	}

	if (pid == 0)
	{
		execve(full_path, argv, environ);
		fprintf(stderr, "%s: 1: %s: not found\n",
			program_name, command);
		free(full_path);
		_exit(127);
	}

	free(full_path);
	return (get_exit_status(pid));
}
