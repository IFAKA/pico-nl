# nl: typed sentence -> one action name, offline (tinycue). The OS builds src/*.c; `make model` rebuilds the model.
VENV ?= .venv
TINYCUE = $(VENV)/bin/tinycue
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wframe-larger-than=1024 -O2
SRC = src/nl.c src/tinycue.c src/model_data.c

# the model: train on commands/, export the C files into src/
model: $(TINYCUE)
	$(TINYCUE) doctor commands/picoos.yaml --extra commands/picoos.extra.yaml --dev commands/picoos.dev.yaml
	$(TINYCUE) train commands/picoos.yaml --extra commands/picoos.extra.yaml --dev commands/picoos.dev.yaml --table-size 4096 -o build/model
	$(TINYCUE) export build/model -o build/device --with-runtime
	cp build/device/tinycue.c build/device/tinycue.h build/device/model_data.c build/device/model_data.h src/

$(TINYCUE):
	python3 -m venv $(VENV)
	$(VENV)/bin/pip install -q tinycue

# runs the real C code on tests/cases.txt (a line is "intent|sentence", "-" = must not run anything)
build/nl_test: $(SRC) src/nl.h src/tinycue.h src/model_data.h tests/nl_test.c Makefile
	@mkdir -p build
	$(CC) $(CFLAGS) -Isrc -o $@ $(SRC) tests/nl_test.c -lm

test: build/nl_test
	build/nl_test < tests/cases.txt

clean:
	rm -rf build
