CC        := gcc
CFLAGS    := -Wall -Wextra -std=c11 -O2
INCLUDES  := -Isrc -Iunity
LDLIBS    := -lm

ORDENACAO := src/ordenacao.c
UNITY     := unity/unity.c
TEST_DIR  := tests/ordenacao

TEST_SRCS := $(wildcard $(TEST_DIR)/test_*.c)
TEST_BINS := $(patsubst $(TEST_DIR)/test_%.c,test_ordenacao_%,$(TEST_SRCS))

.PHONY: all test clean programa

all: test

test: $(TEST_BINS)
	@for bin in $(TEST_BINS); do \
		echo "==> $$bin"; \
		./$$bin || exit 1; \
	done

test_ordenacao_%: $(TEST_DIR)/test_%.c $(ORDENACAO) $(UNITY)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

test-%: test_ordenacao_%
	./$<

programa: src/main.c $(ORDENACAO)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^ $(LDLIBS)

clean:
	rm -f test_ordenacao_* programa
