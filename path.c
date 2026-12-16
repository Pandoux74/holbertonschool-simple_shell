#include "shell.h"

/**
 * get_path - Retrieve PATH from the environment
 *
 * Return: PATH value or NULL
 */
char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}

	return (NULL);
}

/**
 * find_path - Find the full path of a command
 * @command: Command to search for
 *
 * Return: Allocated path or NULL
 */
char *find_path(char *command)
{
	char *path, *copy, *dir, *full_path;

	if (strchr(command, '/') != NULL)
		return (strdup(command));

	path = get_path();
	if (path == NULL)
		return (NULL);

	copy = strdup(path);
	if (copy == NULL)
		return (NULL);

	dir = strtok(copy, ":");
	while (dir != NULL)
	{
		full_path = malloc(strlen(dir) + strlen(command) + 2);
		if (full_path == NULL)
			break;

		sprintf(full_path, "%s/%s", dir, command);

		if (access(full_path, X_OK) == 0)
		{
			free(copy);
			return (full_path);
		}

		free(full_path);
		dir = strtok(NULL, ":");
	}

	free(copy);
	return (NULL);
}
