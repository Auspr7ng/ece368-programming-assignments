CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = pa4
OBJS = main.o task1.o task2.o
TESTDIR = examples
TESTOUT = test_outputs

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c task1.h task2.h
	$(CC) $(CFLAGS) -c main.c

task1.o: task1.c task1.h hbt.h
	$(CC) $(CFLAGS) -c task1.c

task2.o: task2.c task2.h hbt.h
	$(CC) $(CFLAGS) -c task2.c

test: $(TARGET)
	@mkdir -p $(TESTOUT)
	@echo "Testing -e with example tree files"
	@./$(TARGET) -e $(TESTDIR)/tree0.b
	@./$(TARGET) -e $(TESTDIR)/tree1.b
	@./$(TARGET) -e $(TESTDIR)/tree2.b
	@./$(TARGET) -e $(TESTDIR)/tree3.b
	@./$(TARGET) -e $(TESTDIR)/invalidtree0.b
	@./$(TARGET) -e $(TESTDIR)/invalidtree1.b
	@./$(TARGET) -e $(TESTDIR)/invalidtree2.b
	@echo "Testing -b with example operation files"
	@./$(TARGET) -b $(TESTDIR)/ops0.b $(TESTOUT)/ops0.out
	@./$(TARGET) -e $(TESTOUT)/ops0.out
	@./$(TARGET) -b $(TESTDIR)/ops1.b $(TESTOUT)/ops1.out
	@./$(TARGET) -e $(TESTOUT)/ops1.out
	@./$(TARGET) -b $(TESTDIR)/ops2.b $(TESTOUT)/ops2.out
	@./$(TARGET) -e $(TESTOUT)/ops2.out
	@./$(TARGET) -b $(TESTDIR)/ops3.b $(TESTOUT)/ops3.out
	@./$(TARGET) -e $(TESTOUT)/ops3.out

clean:
	rm -f $(TARGET) $(OBJS)
	rm -rf $(TESTOUT)
