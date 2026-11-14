CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -std=c99
LDLIBS  = -lm

DIRS    = $(sort $(wildcard [0-9][0-9]-*))
BINS    = $(addsuffix /solution,$(DIRS))

.PHONY: all run clean

all: $(BINS)

%/solution: %/solution.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

run: all
	@for d in $(DIRS); do echo "===== $$d"; ./$$d/solution; echo; done

clean:
	rm -f $(BINS)
