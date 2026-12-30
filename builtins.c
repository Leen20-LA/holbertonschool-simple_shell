#include "shell.h"

/**
 * handle_builtin - runs a built-in command if args[0] is one
 * @args: the command and its arguments
 * @line: the line buffer, freed if the shell exits
 * @prog: the name the shell was called with
 * @count: the number of the current line
 * @status: pointer to the exit status of the last command
 *
 * Return: 0 if a built-in was run, -1 if args[0] is not a built-in
 */
int handle_builtin(char **args, char *line, char *prog, int count,
		   int *status)
{
	if (strcmp(args[0], "exit") == 0)
	{
		builtin_exit(args, line, prog, count, status);
		return (0);
	}
	if (strcmp(args[0], "env") == 0)
	{
		builtin_env();
		*status = 0;
		return (0);
	}
	return (-1);
}

/**
 * builtin_env - prints the current environment
 */
void builtin_env(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
		i++;
	}
}

/**
 * builtin_exit - exits the shell
 * @args: the command and its arguments
 * @line: the line buffer to free before exiting
 * @prog: the name the shell was called with
 * @count: the number of the current line
 * @status: pointer to the exit status of the last command
 *
 * Return: 2 if the argument is not a valid number in interactive mode
 */
int builtin_exit(char **args, char *line, char *prog, int count,
		 int *status)
{
	int code = *status;

	if (args[1] != NULL)
	{
		code = parse_status(args[1]);
		if (code == -1)
		{
			fprintf(stderr, "%s: %d: exit: Illegal number: %s\n",
				prog, count, args[1]);
			*status = 2;
			if (isatty(STDIN_FILENO))
				return (2);
			code = 2;
		}
	}
	free(args);
	free(line);
	exit(code);
}

/**
 * parse_status - converts an exit argument to a number
 * @str: the string to convert
 *
 * Return: the number modulo 256, or -1 if str is not a valid number
 */
int parse_status(char *str)
{
	long num = 0;
	int i = 0;

	if (str[0] == '\0')
		return (-1);
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		num = num * 10 + (str[i] - '0');
		if (num > 2147483647)
			return (-1);
		i++;
	}
	return ((int)(num % 256));
}
