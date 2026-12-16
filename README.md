# minishell

A Unix shell in C, written by a team of 2 and modelled on bash: pipes, redirections, here-documents, quotes, `$VAR` and `$?` expansion, seven builtins and bash-style Ctrl-C handling, on top of GNU readline.

![A minishell session: the MINISHELL banner, then quotes and expansion through a pipe, a here-document piped into wc and redirected to a file, $? after a failed command, echo -n, cd and pwd, Ctrl-C on a running command and at the prompt](assets/session.gif)

## Example

These command-not-found and leading-pipe errors set `$?`:

```
minishell$ nosuchcmd
nosuchcmd: command not found
minishell$ echo $?
127
minishell$ | wc
minishell: syntax error near unexpected token `|'
minishell$ echo $?
2
minishell$ echo -nnn "a  b"   c
a  b cminishell$
```

## How it works

Each line read by `readline("minishell$ ")` goes through four stages: tokenize, parse, expand, execute.

- The tokenizer turns the line into a linked list of tokens: words and the operators `|`, `<`, `>`, `>>`, `<<`. A word runs until a space, tab or operator outside quotes, so `"a | b"` stays one word with its quotes still in it.
- The parser groups the tokens into a list of `t_cmd`, one per pipeline stage, each holding an `argv` array and a list of redirections. A redirection operator must be followed by a word, and a line that starts with `|` is a syntax error with status 2.
- Expansion scans each argument with the current quote state: `$NAME` and `${NAME}` are replaced from the shell's own environment list, `$?` by the last status, and nothing is expanded inside single quotes. Quotes are stripped in the same scan, so quotes inside a value stay. An unquoted argument that expands to nothing is dropped, and a quoted one is kept as an empty argument.
- Here-documents are read before anything runs. Each `<<` creates its own file in `/tmp` with `O_EXCL`, opens it for writing and for reading, and unlinks it at once, so nothing is left behind. A child reads lines with `readline("> ")` until the delimiter and writes them to the file, expanding `$VAR` and `$?` unless the delimiter is quoted. The parent keeps the read end and turns the `<<` into a plain `<`. Ctrl-C makes the child exit with 130, and the whole line is dropped.
- A lone builtin runs in the shell process, so `cd`, `export`, `unset` and `exit` change the shell itself. If it has redirections, the shell saves its own stdin and stdout first and restores them afterwards. Everything else forks one child per stage: the child `dup2`s the previous pipe's read end onto stdin and the next pipe's write end onto stdout, applies its own redirections in order, then runs the builtin or `execve`s the program found by walking `PATH`. Failed PATH searches exit 127. After `execve` fails, `ENOENT` exits 127, `EACCES` or `EISDIR` exits 126, and other errors exit 1.
- At the prompt, Ctrl-C prints a newline, clears the readline buffer, redraws the prompt and sets `$?` to 130; Ctrl-\ is ignored. While a pipeline runs the shell ignores both and the children restore the defaults. The shell waits for every child but takes `$?` from the last stage only, as `128 + signal` when it was killed. Ctrl-D on an empty prompt prints `exit` and quits.
- When stdin and stdout are both terminals (`isatty`), the shell opens with a banner typed one character at a time. The project allows no sleep function, so each character waits in a short busy loop. Piped input gets no banner, so scripts and testers see only the shell's own output.

The builtins are `echo` (with `-n`, also `-nnn`), `cd` (also `cd -`), `pwd`, `export`, `unset`, `env` and `exit`. There is no `;`, `&&`, `||` or wildcard expansion.

## Build and run

Needs GNU readline, headers and library. When it is installed where the compiler looks by default:

```sh
make
./minishell
```

On macOS the system readline lacks `rl_replace_line`, so point the build at Homebrew's:

```sh
R=$(brew --prefix readline)
CPATH=$R/include LIBRARY_PATH=$R/lib make
```

## Fuzzer and regression cases

[`fuzzer/`](fuzzer/README.md) is a differential fuzzer. It generates shell input, runs it through this shell and through bash, and reports crashes, sanitizer errors and differences. Its README lists the bugs it found, with the cause of each.

`tests/fuzz/` holds the inputs that showed those bugs, numbered by fix. Bugs 21, 22 and 24 came from a code review. With Docker on Linux, `./fuzzer/fuzz.sh corpus .` runs them all against bash.
