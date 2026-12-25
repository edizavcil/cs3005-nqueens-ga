CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

ifeq ($(OS),Windows_NT)
EXE = .exe
RUN =
RM = del /Q
else
EXE =
RUN = ./
RM = rm -f
endif

CORE = src/rng.c src/individual.c src/fitness.c src/validator.c src/selection.c \
	src/crossover.c src/mutation.c src/population.c src/logger.c
RUNNERS = src/ga.c src/random_search.c
APP = $(CORE) $(RUNNERS) src/config.c src/experiment.c src/ui.c src/main.c
TOOLS = summarize$(EXE) convergence$(EXE)

.PHONY: all test tools clean

all: nqueens$(EXE)

nqueens$(EXE): $(APP) include/*.h
	$(CC) $(CFLAGS) $(APP) -o $@

test_a$(EXE): $(CORE) tests/test_a.c include/*.h
	$(CC) $(CFLAGS) $(CORE) tests/test_a.c -o $@

test_b$(EXE): $(CORE) tests/test_b.c include/*.h
	$(CC) $(CFLAGS) $(CORE) tests/test_b.c -o $@

test_c$(EXE): $(CORE) $(RUNNERS) tests/test_c.c include/*.h
	$(CC) $(CFLAGS) $(CORE) $(RUNNERS) tests/test_c.c -o $@

test_d$(EXE): $(CORE) $(RUNNERS) src/config.c src/experiment.c tests/test_d.c include/*.h
	$(CC) $(CFLAGS) $(CORE) $(RUNNERS) src/config.c src/experiment.c tests/test_d.c -o $@

test: test_a$(EXE) test_b$(EXE) test_c$(EXE) test_d$(EXE)
	$(RUN)test_a$(EXE)
	$(RUN)test_b$(EXE)
	$(RUN)test_c$(EXE)
	$(RUN)test_d$(EXE)

tools: $(TOOLS)

summarize$(EXE): tools/summarize.c
	$(CC) $(CFLAGS) tools/summarize.c -o $@ -lm

convergence$(EXE): tools/convergence.c
	$(CC) $(CFLAGS) tools/convergence.c -o $@

clean:
	-$(RM) nqueens$(EXE) test_a$(EXE) test_b$(EXE) test_c$(EXE) test_d$(EXE) $(TOOLS) *.o