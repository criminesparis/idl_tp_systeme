/* Mesure le coût d'un appel système en le comparant à un appel de fonction.
 * getppid est l'un des appels système les plus simples: le noyau rend un
 * entier qu'il a déjà. Presque tout le temps mesuré est donc le coût du
 * passage en mode noyau et du retour. */
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define N 5000000L

static double now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

/* Une fonction ordinaire, que le compilateur n'a pas le droit d'intégrer. */
__attribute__((noinline)) static long fonction(long x)
{
    __asm__("");                /* empêche de supprimer l'appel */
    return x + 1;
}

int main(void)
{
    volatile long sink = 0;

    double t0 = now();
    for (long i = 0; i < N; i++) sink += fonction(i);
    double t_fonction = (now() - t0) / N * 1e9;

    t0 = now();
    for (long i = 0; i < N; i++) sink += getppid();
    double t_syscall = (now() - t0) / N * 1e9;

    printf("appel de fonction : %6.1f ns\n", t_fonction);
    printf("appel système     : %6.1f ns\n", t_syscall);
    printf("rapport           : %6.0f\n", t_syscall / t_fonction);
    return 0;
}
