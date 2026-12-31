CC ?= gcc
CFLAGS := -O2 -Wall -Ithird_party/quickjs -DCONFIG_VERSION=\"flint-0.1\"
QJS_SRC := third_party/quickjs/quickjs.c \
           third_party/quickjs/libregexp.c \
           third_party/quickjs/libunicode.c \
           third_party/quickjs/cutils.c \
           third_party/quickjs/quickjs-libc.c

flint: src/main.c src/flint_fs.c $(QJS_SRC)
	$(CC) $(CFLAGS) -o $@ $^ -lm -ldl -lpthread
	strip $@

clean:
	rm -f flint
