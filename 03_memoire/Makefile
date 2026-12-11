CC ?= cc
CFLAGS ?= -O2 -Wall -g

all: paresseux promesses compte

paresseux: paresseux.c
	$(CC) $(CFLAGS) -o $@ $<

promesses: promesses.c
	$(CC) $(CFLAGS) -o $@ $<

compte: compte.c
	$(CC) $(CFLAGS) -o $@ $<

# Un fichier de 192 Mo de texte pour compte: six millions de lignes de 32 octets
gros.txt:
	yes "une ligne de texte pour le test" | head -n 6000000 > $@

clean:
	rm -rf paresseux promesses compte gros.txt *.dSYM

.PHONY: all clean
