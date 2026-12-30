# Simple Shell (hsh)

A simple UNIX command line interpreter written in C, as a project for Holberton School.
`hsh` reads commands from the standard input and executes them, and behaves like `/bin/sh` for the features it supports.

## Features

- Interactive mode with a prompt: `($) `
- Non-interactive mode (commands from a pipe or a file)
- Commands with arguments, for example `ls -l /tmp`
- Command search in the `PATH`, with no new process created when a command is not found
- Built-ins: `exit` and `env`
- Error messages in the same format as `sh`, using the program name (`argv[0]`)
- End-of-file handling (`Ctrl+D`)

## Requirements

- Ubuntu 20.04 LTS
- `gcc` with the flags `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code style: Betty

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```sh
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($) ls -l /tmp
($) exit
$
```

### Non-interactive mode

```sh
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
$ cat commands.txt | ./hsh
```

### Errors

```sh
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Built-ins

| Command | Description |
| ------- | ----------- |
| `exit [n]` | Exits the shell with status `n`, or the status of the last command if `n` is not given. An invalid `n` prints `Illegal number` and sets the status to 2 |
| `env`   | Prints the current environment |

## How it works

1. Displays the prompt (only when the input is a terminal).
2. Reads a line with `getline`. On end-of-file, the shell exits.
3. Splits the line into a command and its arguments.
4. Checks if the command is a built-in (`exit`, `env`) and runs it.
5. Otherwise, finds the full path of the command in the `PATH`. If it is not found, prints an error and goes back to step 1.
6. Creates a child process with `fork`, runs the command with `execve`, and waits for it with `wait`.
7. Goes back to step 1.

## Exit status

- The status of the last executed command
- `126` if the command exists but cannot be executed (permission denied)
- `127` if the command was not found
- `2` if `exit` gets an invalid number

## Files

| File | Description |
| ---- | ----------- |
| `shell.h` | Header file: includes, prototypes |
| `main.c` | Main loop: prompt, reading input |
| `parse.c` | Splitting the line into arguments |
| `execute.c` | Running commands with `fork`, `execve` and `wait` |
| `path.c` | Finding commands in the `PATH` |
| `builtins.c` | The `exit` and `env` built-ins |
| `man_1_simple_shell` | Manual page |
| `AUTHORS` | List of contributors |

## Manual page

```sh
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
