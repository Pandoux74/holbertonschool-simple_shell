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
 * command_error - Display a command error
 * @program_name: Shell program name
 * @command: Command name
 * @line_number: Current line number
 * @error: Error number
 *
 * Return: Appropriate exit status
 */
static int command_error(char *program_name, char *command,
		int line_number, int error)
{
	if (error == EACCES || error == EPERM)
	{
		fprintf(stderr, "%s: %d: %s: Permission denied\n",
			program_name, line_number, command);
		return (126);
	}

	if (error == ENOENT || error == ENOTDIR)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			program_name, line_number, command);
		return (127);
	}

	fprintf(stderr, "%s: %d: %s: %s\n",
		program_name, line_number, command, strerror(error));

	return (error == ENOMEM ? 1 : 126);
}

/**
 * run_command - Execute a command in a child process
 * @argv: Array of arguments
 * @full_path: Full path of the command
 * @program_name: Shell program name
 * @line: Original input buffer
 * @line_number: Current line number
 *
 * Return: Exit status of the command
 */
static int run_command(char **argv, char *full_path,
		char *program_name, char *line, int line_number)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(program_name);
		return (1);
	}

	if (pid == 0)
	{
		execve(full_path, argv, environ);
		status = command_error(program_name, argv[0],
				       line_number, errno);
		free(full_path);
		free(argv);
		free(line);
		_exit(status);
	}

	return (get_exit_status(pid));
}

/**
 * execute_command - Execute a command with arguments
 * @command: Command string entered by the user
 * @program_name: Shell program name
 * @line: Original input buffer
 * @line_number: Current line number
 *
 * Return: Exit status of the command
 */
int execute_command(char *command, char *program_name,
		    char *line, int line_number)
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
		status = command_error(program_name, argv[0],
				       line_number, errno);
		free(argv);
		return (status);
	}

	status = run_command(argv, full_path, program_name,
			     line, line_number);

	free(full_path);
	free(argv);

	return (status);
}
