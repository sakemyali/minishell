import re

from fuzz.lex import ends_in_heredoc

PROMPT = "minishell$ "
HEREDOC_PROMPT = "> "
EOF_MESSAGE = PROMPT + "exit\n"


def input_lines(script):
    lines = script.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    return lines


def normalise_minishell(out, script):
    kept = []
    pos = 0
    in_heredoc = False
    read_all = True
    for line in input_lines(script):
        echo = HEREDOC_PROMPT + line + "\n"
        if in_heredoc and out.startswith(echo, pos):
            pos += len(echo)
            continue
        echo = PROMPT + line + "\n"
        at = out.find(echo, pos)
        if at < 0:
            read_all = False
            break
        kept.append(out[pos:at])
        pos = at + len(echo)
        in_heredoc = "<<" in line
    rest = out[pos:]
    while read_all and ends_in_heredoc(script) and rest.startswith(HEREDOC_PROMPT):
        rest = rest[len(HEREDOC_PROMPT):]
    if rest.endswith(EOF_MESSAGE):
        rest = rest[:-len(EOF_MESSAGE)]
    kept.append(rest)
    return "".join(kept)


LISTING = re.compile(r"^(declare -x )?([A-Za-z_][A-Za-z0-9_]*)(=.*)?$")
BASH_ONLY_VARS = {"SHLVL", "OLDPWD", "_"}


def listing_name(line):
    m = LISTING.match(line)
    if not m or (not m.group(1) and not m.group(3)):
        return None
    return m.group(2)


COUNTS = re.compile(r"^ *\d+( +\d+)* *$")


def collapse_counts(line):
    return " ".join(line.split()) if COUNTS.match(line) else line


def normalise_listings(out):
    lines = [collapse_counts(line) for line in out.split("\n")]
    result = []
    run = []
    for line in lines + [None]:
        name = listing_name(line) if line is not None else None
        if name:
            if name not in BASH_ONLY_VARS:
                run.append(line)
            continue
        result += sorted(run)
        run = []
        if line is not None:
            result.append(line)
    return "\n".join(result)


BASH_PREFIX = re.compile(r"^bash: (line \d+: )?", re.M)
MINI_PREFIX = re.compile(r"^minishell: ", re.M)
BASH_NOISE = re.compile(r"^(bash: cannot set terminal process group.*|"
                        r"bash: no job control in this shell|exit)\n", re.M)


def normalise_stderr(err, shell):
    if shell == "bash":
        err = err.replace("bash-5.2$ ", "")
        err = BASH_NOISE.sub("", err)
        return BASH_PREFIX.sub("", err)
    return MINI_PREFIX.sub("", err)
