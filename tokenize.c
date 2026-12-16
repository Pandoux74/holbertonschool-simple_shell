#include "shell.h"

/**
 * count_tokens - Count the arguments in a command
 * @line: Command string
 *
 * Return: Number of arguments
 */
static int count_tokens(char *line)
{
	int i, count = 0;
	int in_word = 0;

	for (i = 0; line[i] != '\0'; i++)
	{
		if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n')
			in_word = 0;
		else if (in_word == 0)
		{
			count++;
			in_word = 1;
		}
	}

	return (count);
}

/**
 * tokenize - Split a command into arguments
 * @line: Command string
 *
 * Return: Array of arguments or NULL on failure
 */
char **tokenize(char *line)
{
	char **argv;
	char *token;
	int count, i = 0;

	count = count_tokens(line);

	argv = malloc(sizeof(char *) * (count + 1));
	if (argv == NULL)
		return (NULL);

	token = strtok(line, " \t\n");

	while (token != NULL)
	{
		argv[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}

	argv[i] = NULL;

	return (argv);
}
