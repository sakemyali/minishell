# shell-fuzz

A differential fuzzer for this shell. Run against commit e72366d, it
found most of the bugs below. They include a heap use-after-free in the
parser, quote removal applied to expanded values, a built-in with a
redirection run in a forked child, `exit 42` ending the shell with
status 0, and heredoc bodies that are never expanded. Each bug is fixed
in its own commit, with its input in `tests/fuzz/`.

It generates shell input from a grammar and runs it through minishell
(built with AddressSanitizer and UBSan) and through bash 5.2. It reports
crashes, sanitizer reports, hangs, and differences in stdout, exit
status and the files left behind.

## What it found

Bugs are numbered in commit order. "First seen" is a case id
(`seed:index`) that `./fuzz.sh replay` regenerates.

| # | input | minishell | bash | root cause in e72366d | first seen |
|---|---|---|---|---|---|
| 1 | `ls \|\| wc`, `<<<` | heap use-after-free in free_tokens | syntax error | parse_pipeline frees tokens its caller still owns, parser.c:92 | 1:3 |
| 2 | `echo "${FZ_Q}"` (FZ_Q=x'y"z) | `x'yz` | `x'y"z` | quotes removed again after expansion, expand_cmd.c:76 | 1:11 |
| 3 | `echo '' a` | `a` | ` a` | quoted flags never filled, empty argument dropped, expand_cmd.c:46 | 1:138 |
| 4 | `exit 42`; `ls nope` then end of input | status 0 | 42; 2 | main returns 0, main.c:54 | 1:26 |
| 5 | `cat << A > o1 \| cat << B > o2` | both files get B; the file stays in /tmp | A and B | one fixed path for every heredoc, process_heredocs_utils.c:48 | 1:9 |
| 6 | `echo hi > "o 1"`, `<< "E"` | file named `"o 1"`, limiter never matches | file `o 1` | redirection targets not expanded, expand_cmd.c:69 | 1:0 |
| 7 | `> o1` | nothing created | creates o1 | command without words rejected, parser.c:69 | 1:64 |
| 8 | `<` then `echo $?` | no error, $? unchanged | syntax error, 2 | parse failure returns silently, parser.c:89 | 1:395 |
| 9 | `./plain.txt` (no x bit), `./sub` | status 1 | 126 | errno read after perror, exec_child.c:44 | 1:101 |
| 10 | `exit 9999999999999999999` | UBSan overflow in ft_atoi; after fixes 1 to 9 also a wrapped status | numeric argument required, 2 | ft_atoi on the argument, builtin_exit.c:46 | 1:73 |
| 11 | `exit 1 a` | exits | too many arguments, stays | no argument count check, builtin_exit.c:45 | 1:409 |
| 12 | `export FZ-B=x` | status 0 | 1 | export_var result ignored, builtin_export.c:28 | 1:96 |
| 13 | `cd sub a` | changes to sub | too many arguments, 1 | extra arguments ignored, builtin_cd.c:39 | 1:522 |
| 14 | `export FZ_NEW=1 > o1` then `echo $FZ_NEW` | empty | 1 | lone built-in with a redirection forked, execute_pipeline.c:24 | 1:43 |
| 15 | `export \| grep FZ_Q` | `"x'y"z"` | `"x'y\"z"` | values not escaped, builtin_export_utils.c:21 | 1:24 |
| 16 | `..` as a command | after fixes 1 to 15: 126 | command not found, 127 | PATH search accepts directories, get_cmd_path.c:42 | 2:2434 |
| 17 | `nope`, `exit 2 a`, `echo $?` | after fixes 1 to 15: 1 | 127 (1 in a pipeline) | no argument count check, builtin_exit.c:45 | 2:5774 |
| 18 | `export FZ_NEW=1`, `export FZ_NEW` | value emptied | value kept | env_set called with a NULL value, env_export.c:78 | 1:145 |
| 19 | `cat << E`, `$FZ_A $?`, `E` | `$FZ_A $?` | `alpha 0` | body lines written as read, process_heredocs_utils.c:36 | 1:12 |
| 20 | `echo $1 x $9abc` | `$1 x $9abc` | `x abc` | names must start with a letter, get_var_name.c:20 | 1:70 |
| 21 | `cat << E \| ls /proc/self/fd` | lists the heredoc's descriptor | does not | children keep the other stages' heredocs open, exec_child.c:75 | review |
| 22 | `exit " 42 "`, `exit -- 3` | after fixes 1 to 21: status 2 | 42, 3 | spaces and `--` rejected, builtin_exit.c:28 | review |
| 24 | a file on PATH without the x bit | command not found, 127 | Permission denied, 126 | access(X_OK) only, get_cmd_path.c:42 | review |

Rows 10, 16, 17 and 22 give the status on a later build where they say
so, because earlier bugs hide it on e72366d (`..` gives 1 there, and the
shell exits with 0).
Fix 23 checks `dup` in code that fix 14 added, so it has no row and no
case. Bugs 21, 22 and 24 came from a code review, not from the fuzzer:
the grammar has no `/proc`, no spaces or `--` in `exit` arguments and
no `PATH` changes. The same review found bug 18's first fix broken
(`export NAME` stopped adding new names) and the missing heredoc
expansion (19), which the grammar did not generate at the time.

The four faults known before this work were all found without being
pointed at: the double free (bug 1, case 1:3, 0.04 s of fuzzing), quote
removal over values with the lost empty argument (bugs 2 and 3, 1:11
and 1:138), the forked built-in (bug 14, 1:43) and `exit 42` (bug 4,
1:26, 0.22 s).

### Counting failures

On e72366d, 6440 of the 10000 seed 1 cases fail. That is not 6440 bugs.
`./fuzz.sh attribute` rechecks every failing case on the build after
each fix and credits it to the first build on which it passes. 6436 are
credited to a fix and 4 still fail at the tip (known differences). None
is harness noise. A case with several causes goes to the last of them
in commit order, so the credit says which fix made a case pass, not
which bug caused it: fix 6 is credited with 2809 cases and fix 4 with
1153 because most cases have a heredoc or end with a failing status.

5 credited cases fail again on a later build. In each, a fix exposes
something the earlier code hid. In 4 of them it is a later bug (for
example `export NAME > f` runs in the shell itself after fix 14 and so
shows bug 18), and they pass again from that bug's fix on. The fifth,
1:222, is the redirection-only stage difference below, which shows from
fix 7 on and still fails at the tip.

`./fuzz.sh regress` looks the other way: it runs a campaign on the fixed
build and rechecks each failure on the base. On seeds 1, 53 and 59 no
case fails on the fixed build and passes on the base.

### The fixed build

All 27 corpus cases pass, also with leak checking (`--leaks`, readline
suppressed), with no sanitizer report. On e72366d and each of the 24
fix commits, each case fails until its own fix and passes from then on.
`cd-updates-pwd.txt` comes from a bug e72366d had already fixed, and is
the only case the base passes.

| seed | cases | failing on the fixed build | crash, hang, sanitizer |
|---|---|---|---|
| 1 | 10000 | 5 | 0 |
| 53 (new) | 20000 | 10 | 0 |
| 59 (new) | 20000 | 10 | 0 |

All 25 are the known differences below. Coverage (gcov, libft
excluded) reaches 85.0% of lines and 79.0% of branches at 1000 cases
and 85.3% and 79.4% at 10000; the corpus alone reaches 81.4% and 73.6%.
Of the 172 lines never run, 57 are the startup banner, which only runs
on a terminal. Most of the rest are malloc, fork, pipe and dup2 failure
paths and signal handlers, which no stdin input can reach.

## Known differences, not fixed

- bash reads the heredoc bodies on a line that has a syntax error
  (`<< a <`, `| << a`) before it reports the error. minishell stops at
  the error and runs the body lines as commands. Most remaining
  failures are this.
- A redirection-only stage in a pipeline (`false | < nope`): bash forks
  it and returns 0 in the parent without waiting for its status.
  minishell returns the child's 1.
- bash adds `SHLVL`, `OLDPWD` and `_` to `env` and `export` listings.
  The normaliser drops them from a listing, but not once another
  command has changed it (`env > f`, then `wc f` or `head`).
- bash's built-in `printf` with no arguments returns 2; the external
  one returns 1.
- `$0` expands to nothing; in bash it is `bash`.
- In an unquoted heredoc body, bash takes `\$` and `\\` as escapes and
  `$$` as its pid. minishell has neither. The grammar does not generate
  them.
- With PATH unset, bash also looks for a command in the current
  directory. minishell gives 127.
- Out of scope, so only crashes, hangs and sanitizer reports count:
  `&&`, `||`, `;`, subshells, other bash-only syntax and built-ins, `%`
  job specs, a trailing `|` (interactive bash reads another line), and
  pipelines whose stages race on one file.

## Running it

Everything runs in Docker on Linux. `fuzz.sh` builds an image from
`ubuntu:24.04` pinned by digest, with the given minishell source, and
starts one container per CPU in `FUZZ_CPUS` (default `0,1,2,3`). The
build and every container are limited to those CPUs and 4 GB of memory.
Each container has no network, a non-root user, all capabilities
dropped, no-new-privileges, a pids limit, a read-only root, and tmpfs
work directories that are emptied before every run. No host directory
is mounted (Docker still adds its read-only `/etc/hosts`,
`/etc/hostname` and `/etc/resolv.conf`); results come back on stdout.

Run from this directory, `<minishell-src>` is `..` for the shell as it is
here, or a directory made by `trees` for an older build.

    ./fuzz.sh campaign  <minishell-src> <label> --seed 1 --cases 10000 --shrink 15
    ./fuzz.sh replay    <minishell-src> --case 1:3 [--shrink 1]
    ./fuzz.sh explain   <minishell-src> < case.txt
    ./fuzz.sh corpus    <minishell-src> [--leaks] [--verbose]
    ./fuzz.sh trees     <minishell-repo> <base-commit> <out-dir>
    ./fuzz.sh attribute <out-dir>/f0 <label> <out-dir>/f1 ... <out-dir>/fN
    ./fuzz.sh regress   <fixed-src> <label> <base-src> --seed 1 --cases 10000 --shrink 15
    ./fuzz.sh coverage  <minishell-src> --seed 1 --cases 10000 [--verbose]
    ./fuzz.sh test      <minishell-src>
    ./fuzz.sh probe     <minishell-src> <command>

`trees` writes the base as `f0` and one source tree per later commit that
changes the C code or the Makefile as `f1` to `fN`. `attribute` reads
the failures of a campaign run on `f0` under the same label. `probe`
runs a command in the sandbox, for checking it.

A case id such as `1:3` is the seed and the index; `replay` regenerates
that exact case. A campaign writes to `results/<label>/`:

- `worker*.jsonl` has one JSON object per failing case. Its fields are
  `case`, `script` (the input), `kind`, `sig` and `min` (the minimised
  input).
- `report.txt` groups the failures into buckets.

The corpus is `tests/fuzz/` at the root of the repository. A case is a
plain text file that is fed to both shells on stdin.

The numbers above come from a Linux server (AMD EPYC 9224), with four
containers on four cores. A 10000-case campaign takes about 80 s.

## Limits

- stderr is not compared, so wrong or missing error messages are not
  found.
- Inputs come from a small fixed vocabulary. Long lines, binary input,
  signals and resource exhaustion are not tested. minishell handles a
  long line in quadratic time, which the fuzzer's short lines never
  show.
- A grammar only tests what it generates. Bugs 21, 22 and 24 are outside
  it, and bug 19 was until the grammar was extended.
- There is one oracle: bash 5.2 in interactive mode, with globbing and
  field splitting turned off. Each normalisation and scope rule can
  hide a bug of its kind. Lines of numbers are compared with their
  spacing collapsed, because `wc` pads differently for a pipe and a file,
  so `echo '' 5` does not show bug 3 and `echo '' a` does.
- The apt packages in the image are not pinned, so bash and gcc can
  differ between builds.
- Builds drop `-Werror`, because Ubuntu's gcc warns about unused `write`
  results and a possibly uninitialised `last_pid`.
