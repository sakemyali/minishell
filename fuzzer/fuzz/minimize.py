import copy

REDIRS = ("<", ">", ">>", "<<")


def drop_tokens(case, li, ti, count):
    new = copy.deepcopy(case)
    line = new[li]
    del line["toks"][ti:ti + count]
    if line["toks"]:
        line["toks"][0].pop("glue", None)
    return new


def token_edits(case, li):
    toks = case[li]["toks"]
    for ti, tok in enumerate(toks):
        nxt = toks[ti + 1] if ti + 1 < len(toks) else None
        is_redir = tok["t"] == "op" and tok["v"] in REDIRS
        if is_redir and nxt and nxt["t"] == "word":
            yield drop_tokens(case, li, ti, 2)
        prev = toks[ti - 1] if ti else None
        after_heredoc = prev and prev["t"] == "op" and prev["v"] == "<<"
        if not (tok["t"] == "word" and after_heredoc):
            yield drop_tokens(case, li, ti, 1)


def body_edits(case, li):
    for ti, tok in enumerate(case[li]["toks"]):
        for k in range(len(tok.get("body", [])) - 1):
            new = copy.deepcopy(case)
            del new[li]["toks"][ti]["body"][k]
            yield new


def simpler_pieces(p):
    kind = p[0]
    if kind == "lit":
        if len(p[1]) > 1:
            yield ["lit", p[1][0]]
        if p[1] != "a":
            yield ["lit", "a"]
    elif kind == "sq":
        if p[1]:
            yield ["sq", ""]
            yield ["sq", p[1][:len(p[1]) // 2]]
        yield ["lit", p[1] or "a"]
    elif kind == "dq":
        for i in range(len(p[1])):
            yield ["dq", p[1][:i] + p[1][i + 1:]]
        for q in p[1]:
            for s in simpler_pieces(q):
                if s[0] != "dq":
                    yield ["dq", [s]]
        if all(q[0] == "lit" for q in p[1]):
            yield ["lit", "".join(q[1] for q in p[1]) or "a"]
    else:
        yield ["lit", "a"]


def word_edits(case, li):
    for ti, tok in enumerate(case[li]["toks"]):
        if tok["t"] != "word":
            continue
        pieces = tok["p"]
        for pi, p in enumerate(pieces):
            if len(pieces) > 1:
                new = copy.deepcopy(case)
                del new[li]["toks"][ti]["p"][pi]
                yield new
            for s in simpler_pieces(p):
                new = copy.deepcopy(case)
                new[li]["toks"][ti]["p"][pi] = s
                yield new


def glue_edits(case, li):
    for ti, tok in enumerate(case[li]["toks"]):
        if tok.get("glue"):
            new = copy.deepcopy(case)
            new[li]["toks"][ti].pop("glue")
            yield new


def candidates(case):
    for li in range(len(case)):
        yield case[:li] + case[li + 1:]
    for edits in (token_edits, body_edits, word_edits, glue_edits):
        for li in range(len(case)):
            yield from edits(case, li)


def minimize(case, still_fails, budget=400):
    tries = 0
    changed = True
    while changed and tries < budget:
        changed = False
        for cand in candidates(case):
            if not cand or any(not line["toks"] for line in cand):
                continue
            tries += 1
            if still_fails(cand):
                case = cand
                changed = True
                break
            if tries >= budget:
                break
    return case, tries
