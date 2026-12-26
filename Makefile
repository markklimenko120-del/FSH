.PHONY: build
.PHONY: clean

CC := clang
CFLAGS := -std=c99 -Wall -Wextra -g -O0 
CINCLUDE := -Iinclude
OBJS := build/main.o build/input.o

fsh: $(OBJS)
	$(CC) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(CINCLUDE) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build
	rm -f fsh