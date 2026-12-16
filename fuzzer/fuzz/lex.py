import re

OPS = ["<<<", "&&", "||", ">>", "<<", ">|", "<>", "&>", ">&", "|", "<",
       ">", "&", ";", "(", ")"]
OUT_OF_SCOPE_OPS = {"<<<", "&&", "||", ">|", "<>", "&>", ">&", "&", ";",
                    "(", ")"}
ESCAPES = re.compile(r"[\\`]")
KEYWORDS = {"if", "then", "else", "fi", "for", "while", "until", "do",
            "done", "case", "esac", "function", "select", "time", "coproc",
            "[[", "]]", "{", "}", "!"}


def lex(text):
    toks = []
    i = 0
    unclosed = False
    while i < len(text):
        c = text[i]
        if c in " \t":
            i += 1
            continue
        found = next((o for o in OPS if text.startswith(o, i)), None)
        if found:
            toks.append(("op", found))
            i += len(found)
            continue
        start = i
        quote = None
        while i < len(text):
            c = text[i]
            if quote:
                if c == quote:
                    quote = None
            elif c in "'\"":
                quote = c
            elif c in " \t|<>&;()":
                break
            i += 1
        if quote:
            unclosed = True
        toks.append(("word", text[start:i]))
    return toks, unclosed


def unquoted_part(word):
    out = []
    quote = None
    for c in word:
        if quote:
            if c == quote:
                quote = None
        elif c in "'\"":
            quote = c
        else:
            out.append(c)
    return "".join(out)


def remove_quotes(word):
    out = []
    quote = None
    for c in word:
        if quote:
            if c == quote:
                quote = None
            else:
                out.append(c)
        elif c in "'\"":
            quote = c
        else:
            out.append(c)
    return "".join(out)


def stages(toks):
    stage = []
    for kind, val in toks:
        if kind == "op" and val == "|":
            yield stage
            stage = []
        else:
            stage.append((kind, val))
    yield stage


def targets(stage, ops):
    return {remove_quotes(nxt[1]) for (kind, val), nxt in zip(stage, stage[1:])
            if kind == "op" and val in ops and nxt[0] == "word"}


def racy_pipeline(toks):
    parts = list(stages(toks))
    lists = any(command_words_of(p)[:1] == ["ls"] for p in parts)
    for i, stage in enumerate(parts):
        written = targets(stage, (">", ">>"))
        if written and lists and len(parts) > 1:
            return True
        for j, other in enumerate(parts):
            names = {remove_quotes(v) for k, v in other if k == "word"}
            if i != j and written & names:
                return True
    return False


READERS = {"cat": 0, "sort": 0, "wc": 0, "grep": 1, "head": 1, "tr": 2}


def reads_script(toks):
    stage = next(stages(toks))
    if targets(stage, ("<", "<<")) or any(v == "<<" for k, v in stage):
        return False
    words = [remove_quotes(w) for w in command_words_of(stage)]
    if not words or words[0] not in READERS:
        return False
    operands = [w for w in words[1:] if not w.startswith("-")]
    return len(operands) <= READERS[words[0]]


def command_words_of(stage):
    return next(command_words(stage))


def command_words(toks):
    stage = []
    after_redir = False
    for kind, val in toks:
        if kind == "op":
            if val == "|":
                yield stage
                stage = []
            after_redir = val in ("<", ">", ">>", "<<")
            continue
        if not after_redir:
            stage.append(val)
        after_redir = False
    yield stage


def dollar_quote(word):
    quote = None
    for c, nxt in zip(word, word[1:]):
        if quote:
            if c == quote:
                quote = None
        elif c in "'\"":
            quote = c
        elif c == "$" and nxt in "'\"":
            return True
    return False


def bash_only_word(word):
    if word[0] in "~#" or dollar_quote(word):
        return True
    return bool(ESCAPES.search(unquoted_part(word)))


def stage_out_of_scope(words):
    if not words:
        return None
    if words[0] in (".", ":", "source") or words[0].startswith("%"):
        return "bash builtin " + words[0]
    if words[0] == "env" and len(words) > 1:
        return "env with arguments"
    if words[0] in ("cd", "pwd", "export", "unset", "env"):
        if any(w.startswith("-") for w in words[1:]):
            return words[0] + " with an option"
    return None


def out_of_scope(line):
    toks, unclosed = lex(line)
    if unclosed:
        return "unclosed quote"
    if toks and toks[-1] == ("op", "|"):
        return "trailing pipe continues the line in bash"
    for kind, val in toks:
        if kind == "op" and val in OUT_OF_SCOPE_OPS:
            return "operator " + val
        if kind == "word" and bash_only_word(val):
            return "bash-only syntax in " + val
    if racy_pipeline(toks):
        return "two pipeline stages use the same file"
    if reads_script(toks):
        return "first command reads the script from stdin"
    for stage in command_words(toks):
        reason = stage_out_of_scope([remove_quotes(w) for w in stage])
        if reason:
            return reason
        if stage and stage[0] in KEYWORDS:
            return "keyword " + stage[0]
        if stage and re.match(r"^[A-Za-z_][A-Za-z0-9_]*=", stage[0]):
            return "assignment as command"
    return None


def heredoc_ends(line):
    toks, _ = lex(line)
    ends = []
    for (kind, val), nxt in zip(toks, toks[1:]):
        if kind == "op" and val == "<<" and nxt[0] == "word":
            ends.append(remove_quotes(nxt[1]))
    return ends


def command_lines(script):
    lines = script.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    out = []
    i = 0
    while i < len(lines):
        out.append(lines[i])
        ends = heredoc_ends(lines[i])
        i += 1
        for end in ends:
            while i < len(lines) and lines[i] != end:
                i += 1
            i += 1
    return out


def ends_in_heredoc(script):
    lines = script.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    i = 0
    while i < len(lines):
        ends = heredoc_ends(lines[i])
        i += 1
        for end in ends:
            while i < len(lines) and lines[i] != end:
                i += 1
            if i >= len(lines):
                return True
            i += 1
    return False


def script_out_of_scope(script):
    for line in command_lines(script):
        reason = out_of_scope(line)
        if reason:
            return reason
    return None
