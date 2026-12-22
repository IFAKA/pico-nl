# nl
A typed sentence in, the name of one action out. Offline, no network, no text generation.
Uses [tinycue](https://github.com/avionicharshit-byte/tinycue) (Apache-2.0): a linear classifier over word and
character n-grams, 175 KB in flash (4096-slot table), 17 KB of RAM. It says "unsure" instead of guessing.

`nl_intent("am i online")` -> `"wifi_state"`, or `NULL` when unsure or not a command (`src/nl.h`).
The caller (picoos `do WORDS`) maps the name to a shell line and decides what may run by itself.

- `commands/`: the actions (13) with example sentences, an extra training set and a dev set.
- `src/`: the C code the OS builds. `tinycue.*` and `model_data.*` are generated: `make model`.
- `make test`: runs the C code on `tests/cases.txt` (sentences never used for training; "-" must stay quiet).
  Last run: 50 of 56 right, 0 wrong, 21 of 21 non-commands quiet.

Free text (file names, hosts, wifi names) is not a slot: tinycue slots are value lists or numbers only,
so the OS lifts those words out with rules.
To add an action: write sentences in `commands/`, `make model` (needs `pip install tinycue` in `.venv`), add cases, `make test`.

## License

MIT ([LICENSE](LICENSE)). `src/tinycue.*` and `src/model_data.*` come from tinycue, Apache-2.0 ([license](src/LICENSE.tinycue)).

## Support

If this project helps you, you can support it on Ko-fi: https://ko-fi.com/zfaka
