CC ?= cc
CFLAGS ?= -O2 -Wall -g

all: hello syscost cat_buf

hello: hello.c
	$(CC) $(CFLAGS) -o $@ $<

# Édition de liens statique, sous Linux seulement: la libc est dans le binaire.
hello_static: hello.c
	$(CC) $(CFLAGS) -static -o $@ $<

syscost: syscost.c
	$(CC) $(CFLAGS) -o $@ $<

cat_buf: cat_buf.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf hello hello_static syscost cat_buf gros.bin *.dSYM

.PHONY: all clean
