.PHONY: all gdb san release clean

CC       := clang
CPPFLAGS := -D_POSIX_C_SOURCE=200809L -Iinclude -Iinclude/lexer
BASE_CFLAGS := -std=c99 -Wall -Wextra

OBJS_REL := \
	build/release/main.o \
	build/release/input.o \
	build/release/utils.o \
	build/release/lexer/operator.o \
	build/release/lexer/lexer.o \
	build/release/lexer/worder.o 

OBJS_DBG := $(patsubst build/release/%,build/debug/%,$(OBJS_REL))
OBJS_SAN := $(patsubst build/release/%,build/san/%,$(OBJS_REL))

all: release

release: CFLAGS := $(BASE_CFLAGS) -O2 -DNDEBUG
release: LDFLAGS :=
release: fsh

gdb: CFLAGS := $(BASE_CFLAGS) -O0 -g3 -fno-omit-frame-pointer
gdb: LDFLAGS :=
gdb: fsh-gdb

SAN_FLAGS := -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
san: CFLAGS := $(BASE_CFLAGS) $(SAN_FLAGS)
san: LDFLAGS := -fsanitize=address,undefined
san: fsh-san

fsh: $(OBJS_REL)
	$(CC) $(LDFLAGS) -o $@ $^

fsh-gdb: $(OBJS_DBG)
	$(CC) $(LDFLAGS) -o $@ $^

fsh-san: $(OBJS_SAN)
	$(CC) $(LDFLAGS) -o $@ $^

build/release/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

build/debug/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

build/san/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf build fsh fsh-gdb fsh-san