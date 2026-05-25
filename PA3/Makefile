CC = gcc
CFLAGS = -O3 -std=c99 -Wall -Wshadow -Wvla -pedantic

TARGET = pa3
SRCS = pa3.c tree.c output1.c output2.c output3.c output4.c
OUTDIR = test-out

.PHONY: all check clean

all: $(TARGET)

$(TARGET): $(SRCS) tree.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

check: $(TARGET)
	mkdir -p $(OUTDIR)
	./$(TARGET) examples/3.po $(OUTDIR)/3lr.pr $(OUTDIR)/3rl.pr $(OUTDIR)/3.rdim $(OUTDIR)/3.opt
	diff -u examples/3lr.pr $(OUTDIR)/3lr.pr
	diff -u examples/3rl.pr $(OUTDIR)/3rl.pr
	diff -u examples/3.rdim $(OUTDIR)/3.rdim
	diff -u examples/3.opt $(OUTDIR)/3.opt
	./$(TARGET) examples/8.po $(OUTDIR)/8lr.pr $(OUTDIR)/8rl.pr $(OUTDIR)/8.rdim $(OUTDIR)/8.opt
	diff -u examples/8lr.pr $(OUTDIR)/8lr.pr
	diff -u examples/8rl.pr $(OUTDIR)/8rl.pr
	diff -u examples/8.rdim $(OUTDIR)/8.rdim
	diff -u examples/8.opt $(OUTDIR)/8.opt

clean:
	rm -rf $(TARGET) pa3_test $(OUTDIR)
