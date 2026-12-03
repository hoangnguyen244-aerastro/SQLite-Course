CC ?= cc
CFLAGS += -std=c11 -O2 -Wall -Wextra $(shell pkg-config --cflags gtk+-3.0 sqlite3)
LDLIBS += $(shell pkg-config --libs gtk+-3.0 sqlite3)
all: warehouse
warehouse: main.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)
test:
	python3 -m unittest discover -s tests -v
clean:
	rm -f warehouse
.PHONY: all test clean
