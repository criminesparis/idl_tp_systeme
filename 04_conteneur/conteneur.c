/* Ce programme lance une commande dans un conteneur minimal, sous Linux.
 * Le fils créé par clone reçoit ses propres numéros de processus, son propre
 * nom de machine et ses propres points de montage.
 *
 * Usage, en tant que root: ./conteneur commande [arguments]
 * Exemple: ./conteneur sh */
#define _GNU_SOURCE
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mount.h>
#include <sys/wait.h>
#include <unistd.h>

#define PILE (1024 * 1024)

/* Le fils s'exécute déjà dans les nouveaux namespaces. */
static int fils(void *arg)
{
    char **argv = arg;

    /* Namespace UTS: ce nom n'est visible que dans le conteneur. */
    sethostname("conteneur", 9);

    /* Namespace de montage: nos montages ne sortent pas du conteneur. Le
     * /proc de la machine décrit tous ses processus. On monte donc un
     * nouveau /proc, qui ne décrit que ceux de notre namespace de pid. */
    mount(NULL, "/", NULL, MS_REC | MS_PRIVATE, NULL);
    if (mount("proc", "/proc", "proc", 0, NULL) < 0)
        perror("mount /proc");

    /* À FAIRE (prolongement): changer de racine avec chroot et chdir pour
     * que le conteneur ait ses propres fichiers. */

    execvp(argv[0], argv);
    perror(argv[0]);
    return 127;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s commande [arguments]\n", argv[0]);
        return 1;
    }
    /* clone est la forme générale de fork. Les drapeaux choisissent ce que
     * le fils ne partage plus avec son père. La pile du fils est fournie par
     * l'appelant et elle croît vers le bas, d'où pile + PILE. */
    char *pile = malloc(PILE);
    int drapeaux = CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD;
    pid_t pid = clone(fils, pile + PILE, drapeaux, &argv[1]);
    if (pid < 0) { perror("clone (êtes-vous root ?)"); return 1; }
    fprintf(stderr, "vu de l'extérieur, le conteneur est le processus %d\n", (int)pid);

    int status;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
