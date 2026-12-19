CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O1 -g
SANITIZE := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
CPPFLAGS += -Iinclude
LDLIBS += -lm

LIB_SRC := src/strbuf.c src/list.c src/stats.c src/search.c src/parse.c

# Sanitizer builds use SAN_CC. Apple clang's AddressSanitizer hangs at startup on this
# macOS release, so on macOS prefer Homebrew LLVM when it is installed.
SAN_CC ?= $(CC)
HOMEBREW_CLANG := /opt/homebrew/opt/llvm@22/bin/clang
ifeq ($(shell uname -s),Darwin)
ifneq ($(wildcard $(HOMEBREW_CLANG)),)
SAN_CC := $(HOMEBREW_CLANG)
SANITIZE += -isysroot $(shell xcrun --show-sdk-path)
endif
endif

.PHONY: all test asan clean

all: build/cbl

build:
	mkdir -p build

build/cbl: $(LIB_SRC) src/main.c | build
	$(CC) $(CFLAGS) $(CPPFLAGS) $^ -o $@ $(LDLIBS)

build/cbl-asan: $(LIB_SRC) src/main.c | build
	$(SAN_CC) $(CFLAGS) $(SANITIZE) $(CPPFLAGS) $^ -o $@ $(LDLIBS)

build/test: $(LIB_SRC) tests/test_main.c | build
	$(SAN_CC) $(CFLAGS) $(SANITIZE) $(CPPFLAGS) $^ -o $@ $(LDLIBS)

test: build/test
	./build/test

asan: build/cbl-asan

clean:
	rm -rf build
