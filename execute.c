#include "shell.h"

/**
 * print_error - prints an error in the same format as sh
 * @prog: the name the shell was called with
 * @count: the number of the current line
 * @cmd: the command that failed
 * @msg: the error message
 */
void print_error(char *prog, int count, char *cmd, char *msg)
{
	fprintf(stderr, "%s: %d: %s: %s\n", prog, count, cmd, msg);
}

/**
 * run_child - runs a command in the child process
 * @path: the full path of the command
 * @args: the command and its arguments
 * @line: the line buffer, freed if execve fails
 * @prog: the name the shell was called with
 * @count: the number of the current line
 *
 * Return: does not return if execve succeeds, 126 otherwise
 */
int run_child(char *path, char **args, char *line, char *prog,
	      int count)
{
	execve(path, args, environ);
	print_error(prog, count, args[0], "Permission denied");
	free(path);
	free(args);
	free(line);
	exit(126);
}

/**
 * execute - finds a command and runs it in a new process
 * @args: the command and its arguments
 * @line: the line buffer (freed in the child if execve fails)
 * @prog: the name the shell was called with
 * @count: the number of the current line
 *
 * Return: the exit status of the command
 */
int execute(char **args, char *line, char *prog, int count)
{
	char *path;
	pid_t pid;
	int wstatus;

	path = find_path(args[0]);
	if (path == NULL)
	{
		print_error(prog, count, args[0], "not found");
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(path);
		return (1);
	}
	if (pid == 0)
		run_child(path, args, line, prog, count);
	waitpid(pid, &wstatus, 0);
	free(path);
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	return (1);
}
