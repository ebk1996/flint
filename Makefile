CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -Wpedantic
CFLAGS += -Ithird_party/quickjs -D_GNU_SOURCE -DCONFIG_VERSION='"flint-0.1"'
LDFLAGS ?=
LDLIBS += -lm -ldl -lpthread
QJS_SRC := third_party/quickjs/quickjs.c \
           third_party/quickjs/libregexp.c \
           third_party/quickjs/libunicode.c \
           third_party/quickjs/cutils.c \
           third_party/quickjs/quickjs-libc.c

.PHONY: all quickjs clean test
all: flint

quickjs:
	bash scripts/fetch-quickjs.sh

flint: quickjs src/main.c src/flint_fs.c src/permissions.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ src/main.c src/flint_fs.c $(QJS_SRC) $(LDLIBS)

test: flint
	bash tests/smoke.sh

clean:
	rm -f flint
