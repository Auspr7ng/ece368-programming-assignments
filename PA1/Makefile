CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2
LDFLAGS =

TARGET = pa1
SRCS = pa1.c shell_array.c shell_list.c sequence.c
OBJS = $(SRCS:.c=.o)

EXAMPLES = $(wildcard examples/*.b)
TEST_DIR = .test_tmp

.PHONY: all clean test test-main test-array test-list

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET) test-main test-array test-list
	@echo "All example tests passed."

test-main: $(TARGET)
	@echo "Running main() argument/error handling checks ..."
	@if ./$(TARGET) >/dev/null 2>&1; then \
		echo "  [FAIL] missing arguments should return failure"; \
		exit 1; \
	else \
		echo "  [PASS] missing arguments"; \
	fi
	@if ./$(TARGET) -x examples/15.b $(TEST_DIR)/dummy.out >/dev/null 2>&1; then \
		echo "  [FAIL] invalid option should return failure"; \
		exit 1; \
	else \
		echo "  [PASS] invalid option"; \
	fi
	@if ./$(TARGET) -a examples/not_exist.b $(TEST_DIR)/dummy.out >/dev/null 2>&1; then \
		echo "  [FAIL] invalid input file should return failure"; \
		exit 1; \
	else \
		echo "  [PASS] invalid input file"; \
	fi
	@if ./$(TARGET) -a examples/15.b $(TEST_DIR)/no_such_dir/out.b >/dev/null 2>&1; then \
		echo "  [FAIL] invalid output path should return failure"; \
		exit 1; \
	else \
		echo "  [PASS] invalid output path"; \
	fi

test-array: $(TARGET)
	@echo "Running array mode tests (-a) on examples/*.b ..."
	@fail=0; \
	mkdir -p $(TEST_DIR); \
	for f in $(EXAMPLES); do \
		base=$$(basename "$$f" .b); \
		out="$(TEST_DIR)/$${base}.a.out"; \
		if ! ./$(TARGET) -a "$$f" "$$out" >/dev/null; then \
			echo "  [FAIL] -a $$f (program exited with failure)"; \
			fail=1; \
			continue; \
		fi; \
		in_bytes=$$(wc -c < "$$f" | tr -d ' '); \
		out_bytes=$$(wc -c < "$$out" | tr -d ' '); \
		if [ "$$in_bytes" != "$$out_bytes" ]; then \
			echo "  [FAIL] -a $$f (output size $$out_bytes != input size $$in_bytes)"; \
			fail=1; \
			continue; \
		fi; \
		if ! python3 -c 'import struct,sys; data=open(sys.argv[1],"rb").read(); n=len(data)//8; arr=struct.unpack("<"+"q"*n,data) if len(data)%8==0 else None; ok=(arr is not None) and all(arr[i] <= arr[i+1] for i in range(len(arr)-1)); sys.exit(0 if ok else 1)' "$$out"; then \
			echo "  [FAIL] -a $$f (output is not sorted ascending)"; \
			fail=1; \
		else \
			echo "  [PASS] -a $$f"; \
		fi; \
	done; \
	if [ $$fail -ne 0 ]; then \
		echo "Array mode tests failed."; \
		exit 1; \
	fi

test-list: $(TARGET)
	@echo "Running list mode tests (-l) on examples/*.b ..."
	@fail=0; \
	mkdir -p $(TEST_DIR); \
	for f in $(EXAMPLES); do \
		base=$$(basename "$$f" .b); \
		out="$(TEST_DIR)/$${base}.l.out"; \
		if ! ./$(TARGET) -l "$$f" "$$out" >/dev/null; then \
			echo "  [FAIL] -l $$f (program exited with failure)"; \
			fail=1; \
			continue; \
		fi; \
		in_bytes=$$(wc -c < "$$f" | tr -d ' '); \
		out_bytes=$$(wc -c < "$$out" | tr -d ' '); \
		if [ "$$in_bytes" != "$$out_bytes" ]; then \
			echo "  [FAIL] -l $$f (output size $$out_bytes != input size $$in_bytes)"; \
			fail=1; \
			continue; \
		fi; \
		if ! python3 -c 'import struct,sys; data=open(sys.argv[1],"rb").read(); n=len(data)//8; arr=struct.unpack("<"+"q"*n,data) if len(data)%8==0 else None; ok=(arr is not None) and all(arr[i] <= arr[i+1] for i in range(len(arr)-1)); sys.exit(0 if ok else 1)' "$$out"; then \
			echo "  [FAIL] -l $$f (output is not sorted ascending)"; \
			fail=1; \
		else \
			echo "  [PASS] -l $$f"; \
		fi; \
	done; \
	if [ $$fail -ne 0 ]; then \
		echo "List mode tests failed."; \
		exit 1; \
	fi

clean:
	rm -f $(TARGET) $(OBJS)
	rm -rf $(TEST_DIR)
