# nl: a typed sentence -> one action name, offline. picoos builds src/*.c; `make model` learns data/train_*.txt again.
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wframe-larger-than=1024 -O2
OS ?= ../os
TRAIN = $(wildcard data/train_*.txt)
EXAMS = $(wildcard data/dev.txt data/exam*.txt)

# sentences that also stand in an exam are left out (train/clean.awk), so the exams stay honest
model: build/train
	python3 train/known.py $(OS)/src/words.c $(TRAIN) > data/known.txt
	awk -f train/clean.awk $(EXAMS) $(TRAIN) > build/train.txt
	build/train build/train.txt data/known.txt > build/model_data.c
	mv build/model_data.c src/model_data.c

build/train: train/train.c src/nl.c src/nl.h
	@mkdir -p build
	$(CC) -O3 -Wall -Wextra -ffast-math -o $@ train/train.c src/nl.c -lm

build/nl_test: src/nl.c src/model_data.c src/nl.h tests/nl_test.c
	@mkdir -p build
	$(CC) $(CFLAGS) -Isrc -o $@ src/nl.c src/model_data.c tests/nl_test.c -lm

# the right action for sentences never learnt ("action|sentence")
test: build/nl_test
	build/nl_test < tests/cases.txt

clean:
	rm -rf build
