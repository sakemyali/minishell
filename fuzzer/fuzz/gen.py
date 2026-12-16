import random

ENV = {
    "FZ_A": "alpha",
    "FZ_SP": "a  b",
    "FZ_Q": "x'y\"z",
    "FZ_EMPTY": "",
    "FZ_DOL": "$FZ_A",
    "FZ_OP": "a|b>c",
}
VAR_NAMES = list(ENV) + ["FZ_NEW", "FZ_N1", "FZ_X", "HOME", "PWD", "USER"]
LITERALS = ["a", "b", "hello", "x1", "foo_bar", "42", "0", ".", "sub",
            "in.txt", "two.txt", "nope", "/", "-n", "-nn", "-nx", "-",
            "=", "a=b", "$", "%"]
SQ_CHARS = "ab $\"|><=%. "
DQ_CHARS = "ab '|><=%. "
FILES_IN = ["in.txt", "two.txt", "nope", "sub", "noperm"]
FILES_OUT = ["o1", "o2", "o3", "sub", "ro.txt", "in.txt"]
LIMITERS = ["E", "EOF", "x1"]
BODY_WORDS = ["line", "a b", "  lead", "E1", "x'y", "q\"r", "|", ">", ""]
BODY_EXP = ["$FZ_A x", "${FZ_A}y", "$?", "a $ b", "$", "'$FZ_A'", "\"$FZ_SP\"",
            "$FZ_NEW.$FZ_N1", "${FZ_Q}", "x$FZ_EMPTY-", "$FZ_DOL", "$1 $9a"]
NEW_NAMES = ["FZ_N1", "FZ_N2", "FZ_NEW", "FZ_A"]
EXTERNAL = [["cat"], ["wc", "-l"], ["wc", "-c"], ["grep", "a"],
            ["head", "-n", "1"], ["tr", "a", "b"], ["sort"]]
OTHER = [["true"], ["false"], ["ls"], ["ls", "sub"], ["ls", "nope"],
         ["/bin/echo"], ["printf", "%s."], ["./exe.sh"], ["./plain.txt"],
         ["sub"], ["nope"], ["./nope"]]
JUNK = ["|", "||", "&&", ";", ">", "<", ">>", "<<<", ">|", "&", "(", ")",
        "*", "\\", "\"", "'", "<>"]


def lit(text):
    return ["lit", text]


def word(*pieces):
    return {"t": "word", "p": [list(p) for p in pieces]}


def plain(text):
    return word(lit(text))


def op(text):
    return {"t": "op", "v": text}


class Gen:
    def __init__(self, case_id):
        self.r = random.Random(case_id)

    def chance(self, p):
        return self.r.random() < p

    def pick(self, seq):
        return self.r.choice(seq)

    def text(self, chars, low, high):
        n = self.r.randint(low, high)
        return "".join(self.pick(chars) for _ in range(n))

    def var_piece(self):
        roll = self.r.random()
        if roll < 0.03:
            return ["var", self.pick(["1", "9"])]
        if roll < 0.15:
            return ["var", "?"]
        if roll < 0.3:
            return ["brace", self.pick(VAR_NAMES)]
        return ["var", self.pick(VAR_NAMES)]

    def dq_piece(self):
        parts = []
        for _ in range(self.r.randint(0, 3)):
            if self.chance(0.4):
                parts.append(self.var_piece())
            else:
                parts.append(lit(self.text(DQ_CHARS, 1, 4)))
        return ["dq", parts]

    def piece(self):
        roll = self.r.random()
        if roll < 0.4:
            return lit(self.pick(LITERALS))
        if roll < 0.55:
            return ["sq", self.text(SQ_CHARS, 0, 5)]
        if roll < 0.75:
            return self.dq_piece()
        return self.var_piece()

    def arg(self):
        pieces = [self.piece()]
        while self.chance(0.3):
            pieces.append(self.piece())
        return fix_dollars({"t": "word", "p": pieces})

    def target(self, names):
        roll = self.r.random()
        if roll < 0.6:
            return plain(self.pick(names))
        if roll < 0.75:
            return word(["dq", [lit(self.pick(names))]])
        if roll < 0.85:
            return word(["sq", self.pick(names)])
        return word(self.var_piece())

    def limiter(self):
        name = self.pick(LIMITERS)
        roll = self.r.random()
        if roll < 0.6:
            return plain(name), name, False
        if roll < 0.8:
            return word(["dq", [lit(name)]]), name, True
        return word(["sq", name]), name, True

    def heredoc(self):
        lim, end, _ = self.limiter()
        body = [self.pick(BODY_WORDS) for _ in range(self.r.randint(0, 3))]
        for _ in range(self.r.choice([0, 1, 1, 2])):
            body.insert(self.r.randint(0, len(body)), self.pick(BODY_EXP))
        heredoc = op("<<")
        heredoc["body"] = body + [end]
        return [heredoc, lim]

    def redir(self, reads):
        roll = self.r.random()
        if roll < 0.15:
            return self.heredoc()
        if roll < 0.35 or reads == "need":
            return [op("<"), self.target(FILES_IN)]
        return [op(self.pick([">", ">", ">>"])), self.target(FILES_OUT)]

    def assignment(self):
        roll = self.r.random()
        if roll < 0.1:
            return plain(self.pick(["1BAD=x", "=x", "FZ-B=x"]))
        if roll < 0.4:
            return plain(self.pick(NEW_NAMES))
        name = self.pick(["FZ_NEW", "FZ_N1", "FZ_A", "FZ_X", "FZ_SP"])
        value = self.arg()
        return {"t": "word", "p": [lit(name + "=")] + value["p"]}

    def builtin(self):
        name = self.pick(["echo", "echo", "echo", "cd", "pwd", "export",
                          "unset", "env", "exit"])
        if name == "echo":
            return [plain("echo")] + [self.arg() for _ in range(self.r.randint(0, 3))]
        if name == "cd":
            dest = self.pick(["sub", "..", "/", "/tmp", "nope", "sub/..",
                              "in.txt", None])
            words = [plain("cd")]
            if dest:
                words.append(plain(dest))
            if self.chance(0.1):
                words.append(plain("sub"))
            return words
        if name == "pwd":
            return [plain("pwd")]
        if name == "export":
            if self.chance(0.15):
                return [plain("export"), "|grep", "|sort"]
            self.exported = True
            return [plain("export")] + [self.assignment()
                                        for _ in range(self.r.randint(1, 2))]
        if name == "unset":
            names = ["FZ_A", "FZ_NEW", "FZ_SP", "FZ_X", "1BAD", "FZ_Q"]
            return [plain("unset")] + [plain(self.pick(names))
                                       for _ in range(self.r.randint(1, 2))]
        if name == "env":
            return [plain("env"), "|grep", "|sort"]
        args = [plain("exit")]
        if self.chance(0.8):
            args.append(plain(self.pick(["0", "1", "42", "255", "256", "-1",
                                         "+7", "abc", "9999999999999999999",
                                         "3x"])))
        if self.chance(0.1):
            args.append(plain("2"))
        return args

    def simple(self, first):
        roll = self.r.random()
        if roll < 0.5:
            return self.builtin(), None
        if roll < 0.8:
            argv = self.pick(EXTERNAL)
            reads = "need" if first else "pipe"
        else:
            argv = self.pick(OTHER)
            reads = None
        words = [plain(a) for a in argv]
        if reads == "need" and self.chance(0.4):
            words.append(plain(self.pick(FILES_IN)))
            reads = None
        return words, reads

    def command(self, first):
        words, reads = self.simple(first)
        tail = [w for w in words if isinstance(w, str)]
        words = [w for w in words if not isinstance(w, str)]
        items = [[w] for w in words]
        n_redir = 1 if reads == "need" else 0
        n_redir += self.r.choice([0, 0, 0, 0, 1, 1, 2])
        for i in range(n_redir):
            redir = self.redir(reads if i == 0 else None)
            spot = self.r.randint(1 if items else 0, len(items))
            items.insert(spot, redir)
        toks = [t for group in items for t in group]
        return toks, tail

    def pipeline(self):
        line = {"toks": []}
        for i in range(self.r.choice([1, 1, 1, 1, 2, 2, 3])):
            toks, tail = self.command(i == 0)
            if i:
                line["toks"].append(op("|"))
            line["toks"] += toks
            for extra in tail:
                if extra == "|grep":
                    line["toks"] += [op("|"), plain("grep"), plain("FZ")]
                else:
                    line["toks"] += [op("|"), plain("sort")]
        self.glue(line["toks"])
        return line

    def glue(self, toks):
        for i, t in enumerate(toks):
            if i and self.chance(0.15) and can_glue(toks, i):
                t["glue"] = True

    def malform(self, line):
        for _ in range(self.r.randint(1, 2)):
            spot = self.r.randint(0, len(line["toks"]))
            line["toks"].insert(spot, op(self.pick(JUNK)))
        line["malformed"] = True
        return line

    def case(self):
        lines = []
        self.exported = False
        for _ in range(self.r.choice([1, 2, 2, 3, 3, 4])):
            line = self.pipeline()
            if self.chance(0.08):
                line = self.malform(line)
            lines.append(line)
        if self.exported and self.chance(0.6):
            lines.append(self.listing())
        return lines

    def listing(self):
        toks = [plain(self.pick(["export", "env"])), op("|"), plain("grep"),
                plain("FZ"), op("|"), plain("sort")]
        return {"toks": toks}


def can_glue(toks, i):
    prev, cur = toks[i - 1], toks[i]
    if (prev["t"] == "op") == (cur["t"] == "op"):
        return False
    if cur["t"] == "op" and cur["v"][0] in "<>":
        return not render_word(prev).isdigit()
    return True


def fix_dollars(w):
    pieces = w["p"]
    for i, p in enumerate(pieces[:-1]):
        if p == ["lit", "$"]:
            pieces[i] = ["lit", "%"]
    return w


def render_piece(p):
    kind = p[0]
    if kind == "lit":
        return p[1]
    if kind == "sq":
        return "'" + p[1] + "'"
    if kind == "var":
        return "$" + p[1]
    if kind == "brace":
        return "${" + p[1] + "}"
    return '"' + "".join(render_piece(q) for q in p[1]) + '"'


def render_word(w):
    return "".join(render_piece(p) for p in w["p"])


def render_tok(t):
    return t["v"] if t["t"] == "op" else render_word(t)


def render_line(line):
    out = ""
    for i, t in enumerate(line["toks"]):
        if i and not t.get("glue"):
            out += " "
        out += render_tok(t)
    return out


def lines_of(case):
    out = []
    for line in case:
        out.append(render_line(line))
        for t in line["toks"]:
            out += t.get("body", [])
    return out


def render(case):
    return "".join(text + "\n" for text in lines_of(case))


def generate(case_id):
    return Gen(case_id).case()
