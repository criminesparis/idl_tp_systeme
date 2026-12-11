/* Ce programme demande de la mémoire sans jamais s'en servir, pour voir
 * jusqu'où le noyau accepte de promettre.
 *
 * Usage: ./promesses NOMBRE TAILLE_EN_GO
 * Exemples: ./promesses 64 1      64 allocations de 1 Go
 *           ./promesses 1 1024    une allocation de 1 To */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc < 3) { fprintf(stderr, "usage: %s nombre taille_en_go\n", argv[0]); return 1; }
    int nombre = atoi(argv[1]);
    size_t taille = (size_t)atol(argv[2]) << 30;
    int reussies = 0;
    for (int i = 0; i < nombre; i++)
        if (malloc(taille) != NULL)
            reussies++;
    printf("%d allocations de %s Go réussies sur %d\n", reussies, argv[2], nombre);
    return 0;
}
