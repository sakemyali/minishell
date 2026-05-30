# minishell

*This project has been created as part of the 42 curriculum by mosakura*

## Description

`minishell` is a small command-line shell written in C, inspired by **bash**. It
reads commands from an interactive prompt, parses them into an abstract command
table, and executes them — handling pipes, redirections, here-documents,
environment-variable expansion, quoting, a set of built-in commands, and signal
behaviour that mirrors a real shell.

The goal of the project is to understand how a Unix shell works under the hood:
process creation (`fork`/`execve`), inter-process communication (`pipe`/`dup2`),
file descriptors, the environment, and terminal signal handling.

## Features

- **Interactive prompt** with command history (GNU `readline`).
- **Pipelines** — chain commands with `|` (e.g. `ls -l | grep .c | wc -l`).
- **Redirections** — input `<`, output `>`, and append `>>`.
- **Here-documents** — `<< LIMITER` reads input until the limiter is reached.
- **Quoting** — single quotes (`'…'`) preserve everything literally; double
  quotes (`"…"`) preserve everything except variable expansion.
- **Expansion** — environment variables (`$VAR`) and the last exit status (`$?`).
- **Built-ins** — `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`.
- **Signals** — `Ctrl-C` redisplays a fresh prompt, `Ctrl-\` is ignored at the
  prompt, and `Ctrl-D` exits the shell, matching bash behaviour.
- **Exit status** — `$?` reflects the real exit code of the last command,
  including `128 + signal` when a child is terminated by a signal.

## Technical details

- **Language:** C (compiled with `-Wall -Wextra -Werror`).
- **Line editing:** GNU `readline` / `history`.
- **Execution model:** each command in a pipeline runs in its own child via
  `fork`; pipes are wired with `pipe` and `dup2`; external binaries are resolved
  by walking `PATH` and launched with `execve`.
- **Data model:** the input is tokenized into a token list, parsed into a list
  of `t_cmd` nodes (each with an argument vector and a redirection list); the
  environment is kept as a linked list and converted to a `char **` for `execve`.
- **Helpers:** a trimmed custom **libft** provides the string/list utilities.
- **Build system:** `Makefile` (norm-compliant, builds `libft` recursively).

## Files

The source is organised by responsibility:

- **Entry & loop** — `main.c`, `minishell_loop.c`, `minishell_loop_utils.c`
- **Lexer** — `tokenizer.c`, `tokenizer_utils.c`, `free_tokens.c`
- **Parser** — `parser.c`, `parser_utils.c`, `free_cmds.c`
- **Environment** — `env_init.c`, `env_list.c`, `env_export.c`, `env_to_array.c`, `free_env.c`
- **Built-ins** — `builtin.c`, `builtin_echo.c`, `builtin_cd.c`, `builtin_pwd.c`,
  `builtin_export.c`, `builtin_export_utils.c`, `builtin_unset.c`, `builtin_env.c`, `builtin_exit.c`
- **Expansion** — `expand_cmd.c`, `expand_cmd_utils.c`, `get_var_name.c`, `char_join.c`, `str_join_free.c`, `ft_strndup.c`
- **Redirections & heredoc** — `redir.c`, `process_heredocs.c`, `process_heredocs_utils.c`
- **Execution** — `execute_pipeline.c`, `exec_pipeline.c`, `exec_child.c`, `exec_utils.c`, `get_cmd_path.c`
- **Signals** — `signals.c`
- **Header** — `minishell.h`

## Build

You need a C toolchain and the `readline` library installed.

```bash
make        # build the minishell binary
make clean  # remove object files
make fclean # remove objects and the binary
make re     # rebuild from scratch
```

On macOS, `readline` is typically provided via Homebrew; if the linker cannot
find it, point the build at the Homebrew prefix (e.g. add
`-L$(brew --prefix readline)/lib -I$(brew --prefix readline)/include`).

## Usage

Run the binary and type commands as you would in any shell:

```bash
./minishell
```

Example session:

```
minishell$ echo "hello $USER"
hello mosakura
minishell$ ls -l | grep .c | wc -l
      38
minishell$ export GREETING=hi
minishell$ echo $GREETING | cat -e
hi$
minishell$ cat << EOF > out.txt
> line one
> line two
> EOF
minishell$ cat < out.txt
line one
line two
minishell$ false
minishell$ echo $?
1
minishell$ exit
```
