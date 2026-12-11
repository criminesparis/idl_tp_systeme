/* Ce programme montre l'allocation paresseuse. Il demande 1 Go avec malloc,
 * puis il écrit dans une page sur N. Il affiche à chaque étape le nombre de
 * fautes de page et la mémoire physique réellement occupée.
 *
 * Usage: ./paresseux [N]     N vaut 1 par défaut: toutes les pages */
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>

#define TAILLE (1L << 30)

static void etat(const char *moment)
{
    struct rusage r;
    getrusage(RUSAGE_SELF, &r);
#ifdef __APPLE__
    double mo = r.ru_maxrss / 1e6;      /* macOS compte en octets */
#else
    double mo = r.ru_maxrss / 1e3;      /* Linux compte en kilo-octets */
#endif
    printf("%-28s %8ld fautes de page, %7.1f Mo en mémoire physique\n",
           moment, r.ru_minflt, mo);
}

int main(int argc, char **argv)
{
    long pas = argc > 1 ? atol(argv[1]) : 1;
    long page = sysconf(_SC_PAGESIZE);
    printf("taille d'une page: %ld octets\n", page);

    etat("au départ");
    volatile char *p = malloc(TAILLE);  /* volatile: les écritures ne sont pas supprimées */
    if (p == NULL) { perror("malloc"); return 1; }
    etat("après malloc de 1 Go");

    for (long i = 0; i < TAILLE; i += page * pas)
        p[i] = 1;
    etat("après les écritures");

    free((void *)p);
    return 0;
}
