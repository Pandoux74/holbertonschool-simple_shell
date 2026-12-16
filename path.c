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
 * build_path - Build a command path
 * @dir: Directory
 * @len: Directory length
 * @command: Command name
 *
 * Return: Allocated path or NULL
 */
static char *build_path(char *dir, size_t len, char *command)
{
	char *full_path;

	if (len == 0)
		return (strdup(command));

	full_path = malloc(len + strlen(command) + 2);
	if (full_path == NULL)
		return (NULL);

	memcpy(full_path, dir, len);
	full_path[len] = '/';
	strcpy(full_path + len + 1, command);

	return (full_path);
}

/**
 * find_path - Find the full path of a command
 * @command: Command to search for
 *
 * Return: Allocated path or NULL
 */
char *find_path(char *command)
{
	char *path, *end, *full_path;
	size_t len;
	int denied = 0;

	if (strchr(command, '/') != NULL)
		return (strdup(command));

	path = get_path();
	if (path == NULL)
	{
		errno = ENOENT;
		return (NULL);
	}

	while (1)
	{
		end = strchr(path, ':');
		len = end ? (size_t)(end - path) : strlen(path);
		full_path = build_path(path, len, command);
		if (full_path == NULL)
			return (NULL);

		if (access(full_path, X_OK) == 0)
			return (full_path);

		if (errno == EACCES)
			denied = 1;

		free(full_path);
		if (end == NULL)
			break;
		path = end + 1;
	}

	errno = denied ? EACCES : ENOENT;
	return (NULL);
}
