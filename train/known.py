"""data/known.txt: real words that are one slip away from a word of the table, so that "works" is not mended to "words".
known.py WORDS_C TRAIN_FILE... ; which words are usual is counted in the manual pages of this computer."""
import collections, glob, gzip, re, sys, pathlib
phrases = set(re.findall(r"[a-z]{3,}", " ".join(re.findall(r'"([^"\n]*)"', re.sub(r"/\*.*?\*/", "", open(sys.argv[1]).read(), flags=re.S)))))
met = collections.Counter(w for f in sys.argv[2:] for l in open(f) if "|" in l for w in re.findall(r"[a-z]+", l.split("|", 1)[1]))
table = {w for w, n in met.items() if n >= 3 and 2 < len(w) < 15} | phrases
dictionary = {w.strip() for w in open("/usr/share/dict/words") if w[0].islower()}
usual = collections.Counter()
for f in glob.glob("/usr/share/man/man[1-8]/*"):
    raw = pathlib.Path(f).read_bytes()
    usual.update(set(re.findall(r"[a-z]{3,14}", (gzip.decompress(raw) if f.endswith("gz") else raw).decode(errors="ignore"))))
def slips(w):
    for i in range(len(w) + 1):
        yield w[:i] + w[i + 1:]
        if i + 1 < len(w):
            yield w[:i] + w[i + 1] + w[i] + w[i + 2:]
        for c in "abcdefghijklmnopqrstuvwxyz":
            yield w[:i] + c + w[i + 1:]
            yield w[:i] + c + w[i:]
def swaps(w):
    return {w[:i] + w[i + 1] + w[i] + w[i + 2:] for i in range(len(w) - 1)} - {w}
# "paly" and "opne" are far more often a hurried "play" and "open" than words of their own
hurried = {s for w, n in met.items() if n >= 15 and len(w) > 3 for s in swaps(w) if usual[s] < 40}
hurried |= {s for w, n in met.items() if n >= 15 and len(w) > 3 for i in range(1, len(w)) if w[i] == w[i - 1] and (s := w[:i] + w[i + 1:]) and usual[s] < 15 and met[s] < 8}
near = {s for w in table for s in slips(w)}
def real(w):
    return w in dictionary or any(w.endswith(e) and (w[:-len(e)] in dictionary or w[:-len(e)] + "e" in dictionary) for e in ("s", "es", "ed", "ing", "er", "ly"))
out = {w for w in near - table if usual[w] >= 4 and real(w)} | (phrases - {w for w, n in met.items() if n >= 3})
out |= {w for w, n in met.items() if n < 3 and real(w)}
out -= hurried
# slips in the training sentences themselves: "-opne", so that the trainer does not take them for words
def inner(w):
    return {w[:i] + w[i + 1:] for i in range(1, len(w) - 1)} | swaps(w)
wrong = {s for w, n in met.items() if n >= 15 and len(w) > 3 for s in inner(w) if 3 <= met[s] < 12 and len(s) > 3 and s not in dictionary and s not in phrases and not real(s) and usual[s] < 15}
print(" ".join(sorted(out - wrong)), " ".join("-" + w for w in sorted(wrong)))
