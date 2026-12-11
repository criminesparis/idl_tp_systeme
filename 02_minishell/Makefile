CC ?= cc
CFLAGS ?= -Wall -Wextra -g
ETAPE ?= 6

msh: msh.c parse.c parse.h
	$(CC) $(CFLAGS) -o $@ msh.c parse.c

# Compare msh à sh sur les tests des étapes 1 à ETAPE: make check ETAPE=3
check: msh
	python3 tests/run.py ./msh $(ETAPE)

clean:
	rm -rf msh msh.dSYM tests/tmp

.PHONY: check clean
