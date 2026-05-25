CC = gcc
CFLAGS = -O3 -std=c99 -Wall -Wshadow -Wvla -pedantic

TARGET = pa2
SRCS = $(wildcard *.c)

.PHONY: all clean test test-sample test-smoke test-main test-large

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

test: test-sample test-smoke test-main

test-large: $(TARGET)
	@echo "[large] 500.pr"
	@/usr/bin/time -p ./$(TARGET) examples/500.pr /tmp/500.po /tmp/500.dim /tmp/500.pck
	@test -s /tmp/500.po && test -s /tmp/500.dim && test -s /tmp/500.pck
	@echo "[large] 1K.pr"
	@/usr/bin/time -p ./$(TARGET) examples/1K.pr /tmp/1K.po /tmp/1K.dim /tmp/1K.pck
	@test -s /tmp/1K.po && test -s /tmp/1K.dim && test -s /tmp/1K.pck

test-sample: $(TARGET)
	./$(TARGET) examples/3.pr /tmp/3.po /tmp/3.dim /tmp/3.pck
	diff -u examples/3.po /tmp/3.po
	diff -u examples/3.dim /tmp/3.dim
	diff -u examples/3.pck /tmp/3.pck

	./$(TARGET) examples/8.pr /tmp/8.po /tmp/8.dim /tmp/8.pck
	diff -u examples/8.po /tmp/8.po
	diff -u examples/8.dim /tmp/8.dim
	diff -u examples/8.pck /tmp/8.pck

test-smoke: $(TARGET)
	./$(TARGET) examples/100.pr /tmp/100.po /tmp/100.dim /tmp/100.pck
	test -s /tmp/100.po
	test -s /tmp/100.dim
	test -s /tmp/100.pck

test-main: $(TARGET)
	if ./$(TARGET); then exit 1; fi
	if ./$(TARGET) examples/3.pr; then exit 1; fi
	if ./$(TARGET) examples/3.pr /tmp/a /tmp/b; then exit 1; fi
	if ./$(TARGET) examples/3.pr /tmp/a /tmp/b /tmp/c /tmp/d; then exit 1; fi
	if ./$(TARGET) examples/not_exists.pr /tmp/a /tmp/b /tmp/c; then exit 1; fi
	if ./$(TARGET) examples/3.pr /tmp/a /dev/null/bad /tmp/c; then exit 1; fi

clean:
	rm -f $(TARGET) *.o
