# nl
A typed sentence in, the name of one action out ("copy todo.txt to work" -> `copy_file`). Offline: no network, no text generation.
A table of 4096 x 57 small weights (233 KB of flash, about 1 KB of RAM) over words, word pairs and letter groups; the trainer is one C file and takes about a second.

`nl_guess(sentence, &g)` gives the best and the second action with percents (`src/nl.h`); `none` = not an order.
picoos (`src/words.c` there) cuts a sentence into orders, finds the details and writes the command lines. It also uses `nl_words` and `nl_known` to mend typing slips.

- `data/ACTIONS.md`: the actions. `data/train_*.txt`: `action|sentence`, what it learns from. `data/known.txt`: made by `train/known.py`, real words that must not be mended.
- `data/dev.txt`, `data/exam*.txt`: `sentence => command line`, never learnt from (`train/clean.awk` takes them out).
- `make model` (needs the picoos repo at `OS=../os`) learns again and writes `src/model_data.c`; `make test` runs `tests/cases.txt`.

To add an action: a line in `ACTIONS.md`, 50 or more sentences in a `train_*.txt`, `make model`, then its command line in picoos.

## Exams
Whole orders right (every line and detail), first try, 180 orders and 20 non-orders each, a quarter or more with typing slips. After each one its causes were fixed, so a second try is not blind.

| exam | first try | after fixing | non-orders quiet, first try |
|---|---|---|---|
| exam2 (hurried, slang) | 135 | 177 | 17 |
| exam3 | 154 | 175 | 19 |
| exam4 | 161 (14 of its lines were also learnt from) | 174 | 20 |
| exam5 | 157 | 171 | 20 |

## License

MIT ([LICENSE](LICENSE)).

## Support

If this project helps you, you can support it on Ko-fi: https://ko-fi.com/zfaka
