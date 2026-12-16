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
 * run_command - Execute a command in a child process
 * @argv: Array of arguments
 * @full_path: Full path of the command
 * @program_name: Shell program name
 *
 * Return: Exit status of the command
 */
static int run_command(char **argv, char *full_path,
		char *program_name)
{
	pid_t pid;

	pid = fork();
	if (pid == -1)
	{
		perror(program_name);
		return (1);
	}

	if (pid == 0)
	{
		execve(full_path, argv, environ);
		fprintf(stderr, "%s: 1: %s: not found\n",
			program_name, argv[0]);
		free(full_path);
		free(argv);
		_exit(127);
	}

	return (get_exit_status(pid));
}

/**
 * execute_command - Execute a command with arguments
 * @command: Command string entered by the user
 * @program_name: Shell program name
 *
 * Return: Exit status of the command
 */
int execute_command(char *command, char *program_name)
{
	char **argv;
	char *full_path;
	int status;

	argv = tokenize(command);
	if (argv == NULL)
		return (1);

	if (argv[0] == NULL)
	{
		free(argv);
		return (0);
	}

	full_path = find_path(argv[0]);
	if (full_path == NULL)
	{
		fprintf(stderr, "%s: 1: %s: not found\n",
			program_name, argv[0]);
		free(argv);
		return (127);
	}

	status = run_command(argv, full_path, program_name);

	free(full_path);
	free(argv);

	return (status);
}
