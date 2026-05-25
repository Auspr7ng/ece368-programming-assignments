CC = gcc
CFLAGS = -std=c99 -pedantic -Wvla -Wall -Wshadow -O3

.PHONY: clean test

pa5: pa5.c river.c dijkstra.c output.c pa5.h
	$(CC) $(CFLAGS) pa5.c river.c dijkstra.c output.c -o pa5

test: pa5
	./pa5 examples/river.in0 /tmp/pa5_in0.out1 /tmp/pa5_in0.out2
	./pa5 examples/river.in1 /tmp/pa5_in1.out1 /tmp/pa5_in1.out2
	./pa5 examples/river.in2 /tmp/pa5_in2.out1 /tmp/pa5_in2.out2
	./pa5 examples/river.in3 /tmp/pa5_in3.out1 /tmp/pa5_in3.out2
	diff -u examples/river.in0.out2 /tmp/pa5_in0.out2
	diff -u examples/river.in1.out2 /tmp/pa5_in1.out2
	diff -u examples/river.in2.out2 /tmp/pa5_in2.out2
	diff -u examples/river.in3.out2 /tmp/pa5_in3.out2
	python3 validate_path.py examples/river.in0 /tmp/pa5_in0.out1 /tmp/pa5_in0.out2
	python3 validate_path.py examples/river.in1 /tmp/pa5_in1.out1 /tmp/pa5_in1.out2
	python3 validate_path.py examples/river.in2 /tmp/pa5_in2.out1 /tmp/pa5_in2.out2
	python3 validate_path.py examples/river.in3 /tmp/pa5_in3.out1 /tmp/pa5_in3.out2

clean:
	rm -f pa5
