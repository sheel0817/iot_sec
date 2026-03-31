PROGRAM := bad_code_example26
SRC := bad_code_example26.c

GCC := gcc

COMMON_WARNINGS := -Wall -Wextra -Wpedantic
GCC_BASE_FLAGS := $(COMMON_WARNINGS)

DEBUG_FLAGS := -O0 -g3
RELEASE_FLAGS := -O2
SANITIZER_FLAGS := -O1 -g3 -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all simple gcc gcc-release gcc-debug gcc-sanitize clean help

all: gcc-release

simple:
	$(GCC) $(SRC)

gcc: gcc-release

gcc-release:
	$(GCC) $(GCC_BASE_FLAGS) $(RELEASE_FLAGS) $(SRC) -o $(PROGRAM)-gcc

gcc-debug:
	$(GCC) $(GCC_BASE_FLAGS) $(DEBUG_FLAGS) $(SRC) -o $(PROGRAM)-gcc-debug

gcc-sanitize:
	$(GCC) $(GCC_BASE_FLAGS) $(SANITIZER_FLAGS) $(SRC) -o $(PROGRAM)-gcc-sanitize

clean:
	rm -f a.out $(PROGRAM)-gcc $(PROGRAM)-gcc-debug $(PROGRAM)-gcc-sanitize

help:
	@printf '%s\n' \
		'Available targets:' \
		'  make simple          Build with plain GCC command and default output (a.out)' \
		'  make gcc-release     Build optimized binary with GCC' \
		'  make gcc-debug       Build debug binary with GCC' \
		'  make gcc-sanitize    Build GCC binary with AddressSanitizer and UBSan' \
		'  make clean           Remove build outputs'