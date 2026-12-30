#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define PROMPT "($) "
#define DELIMS " \t\r\n"

extern char **environ;

/* main.c */
int process_line(char *line, char *prog, int count, int *status);

/* parse.c */
int count_tokens(char *line);
char **split_line(char *line);

/* builtins.c */
int handle_builtin(char **args, char *line, char *prog, int count,
		   int *status);
void builtin_env(void);
int builtin_exit(char **args, char *line, char *prog, int count,
		 int *status);
int parse_status(char *str);

/* path.c */
char *_getenv(const char *name);
char *build_path(char *dir, char *cmd);
char *find_path(char *cmd);

/* execute.c */
void print_error(char *prog, int count, char *cmd, char *msg);
int execute(char **args, char *line, char *prog, int count);
int run_child(char *path, char **args, char *line, char *prog,
	      int count);

#endif /* SHELL_H */
