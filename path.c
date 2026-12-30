#include "shell.h"

/**
 * _getenv - gets the value of an environment variable
 * @name: the name of the variable
 *
 * Return: a pointer to the value, or NULL if it is not set
 */
char *_getenv(const char *name)
{
	int i = 0;
	size_t len;

	if (name == NULL || environ == NULL)
		return (NULL);
	len = strlen(name);
	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * build_path - joins a directory and a command name with a slash
 * @dir: the directory
 * @cmd: the command name
 *
 * Return: the new string (to free), or NULL if malloc fails
 */
char *build_path(char *dir, char *cmd)
{
	char *full;

	full = malloc(strlen(dir) + strlen(cmd) + 2);
	if (full == NULL)
		return (NULL);
	sprintf(full, "%s/%s", dir, cmd);
	return (full);
}

/**
 * find_path - finds the full path of a command
 * @cmd: the command name
 *
 * Return: the full path (to free), or NULL if the command is not found
 */
char *find_path(char *cmd)
{
	char *path, *copy, *dir, *full;
	struct stat st;

	if (strchr(cmd, '/') != NULL)
	{
		if (stat(cmd, &st) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = _getenv("PATH");
	if (path == NULL || path[0] == '\0')
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir != NULL)
	{
		full = build_path(dir, cmd);
		if (full != NULL && access(full, X_OK) == 0 &&
		    stat(full, &st) == 0 && !S_ISDIR(st.st_mode))
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}
