CC = gcc
FLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -g -O2 -Iinclude
COMMON = src/gtpu.c src/tunnel.c src/network.c src/logger.c
HEADERS = include/gtpu.h include/lab.h
.PHONY: all test demo sanitize clean valgrind
all: build/upf build/gnodeb

build:
	mkdir -p build
build/%: src/%.c $(COMMON) $(HEADERS) | build
	$(CC) $(FLAGS) $(CFLAGS) $< $(COMMON) -o $@
build/unit: tests/unit.c $(COMMON) $(HEADERS) | build
	$(CC) $(FLAGS) $(CFLAGS) $< $(COMMON) -o $@
test: all build/unit
	./build/unit
	python3 tests/integration.py
demo: all
	python3 tests/integration.py
sanitize:
	$(MAKE) clean
	$(MAKE) test CFLAGS="-O1 -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie"
	$(MAKE) clean
valgrind: build/unit
	valgrind --leak-check=full --error-exitcode=1 ./build/unit
clean:
	rm -rf build
