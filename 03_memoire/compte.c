/* Ce programme compte les lignes d'un fichier de deux façons, avec read
 * dans un tampon puis avec mmap. Il chronomètre les deux.
 *
 * Usage: ./compte fichier */
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static double now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

static long compte(const char *p, long n)
{
    long lignes = 0;
    for (const char *q = p; (q = memchr(q, '\n', n - (q - p))) != NULL; q++)
        lignes++;
    return lignes;
}

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: %s fichier\n", argv[0]); return 1; }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) { perror(argv[1]); return 1; }
    struct stat st;
    fstat(fd, &st);

    /* Avec read: le noyau recopie les octets dans notre tampon. */
    static char buf[1 << 16];
    double t0 = now();
    long lignes = 0;
    ssize_t n;
    while ((n = read(fd, buf, sizeof buf)) > 0)
        lignes += compte(buf, n);
    printf("read : %ld lignes en %.3f s\n", lignes, now() - t0);

    /* Avec mmap: les pages du fichier apparaissent dans notre espace
     * d'adressage, sans recopie. */
    t0 = now();
    char *p = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED) { perror("mmap"); return 1; }
    lignes = compte(p, st.st_size);
    printf("mmap : %ld lignes en %.3f s\n", lignes, now() - t0);

    munmap(p, st.st_size);
    close(fd);
    return 0;
}
