/* Ce fichier déclare le découpage d'une ligne de commande. Il est fourni et
 * vous n'avez pas à le modifier.
 *
 * Une ligne comme
 *     sort < noms.txt | uniq -c > compte.txt &
 * devient une struct line de deux commandes reliées par un tube.
 *     cmds[0]: argv = {"sort", NULL},       in = "noms.txt"
 *     cmds[1]: argv = {"uniq", "-c", NULL}, out = "compte.txt"
 *     background = 1
 */
#ifndef PARSE_H
#define PARSE_H

#define MAX_ARGS 64     /* mots par commande, NULL final compris */
#define MAX_CMDS 16     /* commandes reliées par des tubes */
#define MAX_TEXT 4096   /* caractères d'une ligne */

struct cmd {
    char *argv[MAX_ARGS];   /* argv[0] est le programme, la liste finit par NULL */
    char *in;               /* fichier qui suit <, ou NULL */
    char *out;              /* fichier qui suit > ou >>, ou NULL */
    int append;             /* 1 si la redirection est >> */
};

struct line {
    struct cmd cmds[MAX_CMDS];  /* cmds[0] | cmds[1] | ... */
    int ncmds;                  /* 0 pour une ligne vide ou un commentaire */
    int background;             /* 1 si la ligne finit par & */
    char text[2 * MAX_TEXT];    /* stockage des mots, à ne pas utiliser */
};

/* Découpe le texte dans l. Renvoie 0 si tout va bien et -1 pour une erreur
 * de syntaxe, après avoir écrit un message sur la sortie d'erreur.
 * Les guillemets simples et doubles regroupent des mots: echo "a b".
 * Un mot qui commence par # ouvre un commentaire jusqu'à la fin de la ligne. */
int parse_line(const char *text, struct line *l);

/* Affiche le découpage sur la sortie d'erreur, pour comprendre et déboguer. */
void print_line(const struct line *l);

#endif
