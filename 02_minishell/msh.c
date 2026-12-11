/* msh est un mini-shell, à compléter en six étapes (voir README.md).
 *
 * Ce squelette lit les lignes, les découpe avec parse_line et appelle
 * run_line, que vous devez écrire. Lancez ./msh -p pour voir le découpage de
 * chaque ligne. Lancez make check ETAPE=n pour tester les étapes 1 à n. */
#include "parse.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int last_status = 0;     /* code de retour de la dernière commande */

/* Convertit le statut rendu par waitpid en code de retour à la manière de sh. */
static int status_to_code(int status)
{
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    if (WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    return 1;
}

/* Exécute une ligne découpée. À vous de l'écrire.
 *
 * Étape 1. Lancez l->cmds[0] dans un fils avec fork et execvp, puis attendez
 * sa fin avec waitpid et rangez son code de retour dans last_status avec
 * status_to_code. Si execvp échoue, le fils affiche l'erreur avec perror et
 * se termine par _exit(127).
 *
 * Les étapes suivantes sont décrites dans README.md. */
static void run_line(struct line *l)
{
    (void)l;
    (void)status_to_code;
    fprintf(stderr, "msh: run_line reste à écrire\n");
    last_status = 1;
}

int main(int argc, char **argv)
{
    int debug = argc > 1 && strcmp(argv[1], "-p") == 0;
    int interactive = isatty(0);
    char text[MAX_TEXT];
    struct line l;

    for (;;) {
        if (interactive) {
            fputs("msh$ ", stderr);
        }
        if (fgets(text, sizeof text, stdin) == NULL)
            break;
        if (parse_line(text, &l) < 0) { last_status = 2; continue; }
        if (debug) print_line(&l);
        if (l.ncmds > 0)
            run_line(&l);
    }
    return last_status;
}
