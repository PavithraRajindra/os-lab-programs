CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -D_DEFAULT_SOURCE -g
LDLIBS  = -pthread
BIN     = bin

SRCS    = $(wildcard *.c)
PROGS   = $(patsubst %.c,$(BIN)/%,$(SRCS))

.PHONY: all clean

all: $(PROGS)

$(BIN)/%: %.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -rf $(BIN)
