#include "shell.h"

/**
 * count_tokens - counts the words in a line
 * @line: the line to count
 *
 * Return: the number of words
 */
int count_tokens(char *line)
{
	int i = 0, count = 0, in_word = 0;

	while (line[i] != '\0')
	{
		if (strchr(DELIMS, line[i]) != NULL)
			in_word = 0;
		else if (in_word == 0)
		{
			in_word = 1;
			count++;
		}
		i++;
	}
	return (count);
}

/**
 * split_line - splits a line into an array of words
 * @line: the line to split (it is changed by strtok)
 *
 * Return: a NULL terminated array of pointers into line,
 * or NULL if malloc fails
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	int i = 0;

	args = malloc(sizeof(char *) * (count_tokens(line) + 1));
	if (args == NULL)
		return (NULL);
	token = strtok(line, DELIMS);
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, DELIMS);
	}
	args[i] = NULL;
	return (args);
}
