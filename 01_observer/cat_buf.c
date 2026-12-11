/* Recopie l'entrée standard sur la sortie standard avec read et write, par
 * blocs de la taille donnée en argument. Le nombre d'appels système et le
 * débit sont écrits sur la sortie d'erreur.
 *
 * Usage: ./cat_buf TAILLE < fichier > /dev/null */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    size_t size = argc > 1 ? strtoul(argv[1], NULL, 10) : 4096;
    char *buf = malloc(size);
    if (buf == NULL || size == 0) { fprintf(stderr, "taille invalide\n"); return 1; }

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long calls = 0, total = 0;
    ssize_t n;
    while ((n = read(0, buf, size)) > 0) {
        if (write(1, buf, n) != n) { perror("write"); return 1; }
        calls += 2;
        total += n;
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double dt = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) * 1e-9;
    fprintf(stderr, "tampon %7zu octets : %9ld appels système, %6.3f s, %8.1f Mo/s\n",
            size, calls, dt, total / dt / 1e6);
    free(buf);
    return 0;
}
