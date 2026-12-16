#include "shell.h"

/**
 * print_env - Print the current environment
 *
 * Return: 0 on success, 1 on failure
 */
int print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (printf("%s\n", environ[i]) < 0)
			return (1);
	}

	return (0);
}
