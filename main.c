#include "shell.h"

/**
 * process_line - splits one command line and runs it
 * @line: the line read from the input
 * @prog: the name the shell was called with (argv[0])
 * @count: the number of the current line
 * @status: pointer to the exit status of the last command
 *
 * Return: 1 if the shell must exit, 0 otherwise
 */
int process_line(char *line, char *prog, int count, int *status)
{
	char **args;
	int ret;

	args = split_line(line);
	if (args == NULL)
		return (0);
	if (args[0] == NULL)
	{
		free(args);
		return (0);
	}
	ret = handle_builtin(args, line, prog, count, status);
	if (ret == -1)
		*status = execute(args, line, prog, count);
	free(args);
	return (0);
}

/**
 * main - entry point of the simple shell
 * @ac: number of arguments (unused)
 * @av: array of arguments
 *
 * Return: the exit status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	size_t size = 0;
	ssize_t nread;
	int count = 0, status = 0, interactive;

	(void)ac;
	interactive = isatty(STDIN_FILENO);
	while (1)
	{
		if (interactive)
		{
			write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
			fflush(stdout);
		}
		nread = getline(&line, &size, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		count++;
		process_line(line, av[0], count, &status);
	}
	free(line);
	return (status);
}
