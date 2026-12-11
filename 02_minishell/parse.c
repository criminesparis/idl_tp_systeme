/* Ce fichier découpe une ligne de commande. Il est fourni et vous n'avez pas
 * à le modifier. */
#include "parse.h"
#include <stdio.h>
#include <string.h>

enum tok { T_WORD, T_PIPE, T_IN, T_OUT, T_APPEND, T_BG, T_END, T_ERR };

/* Lit le prochain élément à partir de *pp. Un mot est recopié dans *store,
 * sans ses guillemets. *word pointe alors sur cette copie. */
static enum tok next_token(const char **pp, char **store, char **word)
{
    const char *p = *pp;
    while (*p == ' ' || *p == '\t' || *p == '\n') p++;
    switch (*p) {
    case '\0': case '#': *pp = p; return T_END;
    case '|': *pp = p + 1; return T_PIPE;
    case '<': *pp = p + 1; return T_IN;
    case '&': *pp = p + 1; return T_BG;
    case '>':
        if (p[1] == '>') { *pp = p + 2; return T_APPEND; }
        *pp = p + 1; return T_OUT;
    }
    char *w = *store;
    *word = w;
    while (*p && !strchr(" \t\n|<>&", *p)) {
        if (*p == '"' || *p == '\'') {
            char quote = *p++;
            while (*p && *p != quote) *w++ = *p++;
            if (*p != quote) return T_ERR;
            p++;
        } else {
            *w++ = *p++;
        }
    }
    *w++ = '\0';
    *store = w;
    *pp = p;
    return T_WORD;
}

static int syntax_error(const char *what)
{
    fprintf(stderr, "msh: erreur de syntaxe: %s\n", what);
    return -1;
}

int parse_line(const char *text, struct line *l)
{
    memset(l, 0, sizeof *l);
    if (strlen(text) >= MAX_TEXT) return syntax_error("ligne trop longue");
    char *store = l->text;
    struct cmd *c = &l->cmds[0];
    int argc = 0;
    for (;;) {
        char *word = NULL;
        enum tok t = next_token(&text, &store, &word);
        switch (t) {
        case T_WORD:
            if (l->background) return syntax_error("texte après &");
            if (argc >= MAX_ARGS - 1) return syntax_error("trop de mots");
            c->argv[argc++] = word;
            break;
        case T_IN: case T_OUT: case T_APPEND: {
            enum tok f = next_token(&text, &store, &word);
            if (f != T_WORD) return syntax_error("nom de fichier attendu après une redirection");
            if (t == T_IN) c->in = word;
            else { c->out = word; c->append = (t == T_APPEND); }
            break;
        }
        case T_PIPE:
            if (argc == 0) return syntax_error("commande vide avant |");
            if (l->ncmds >= MAX_CMDS - 1) return syntax_error("trop de tubes");
            l->ncmds++;
            c = &l->cmds[l->ncmds];
            argc = 0;
            break;
        case T_BG:
            if (argc == 0) return syntax_error("commande vide avant &");
            l->background = 1;
            break;
        case T_END:
            if (argc > 0) l->ncmds++;
            else if (l->ncmds > 0) return syntax_error("commande vide après |");
            else if (c->in || c->out) return syntax_error("redirection sans commande");
            return 0;
        case T_ERR:
            return syntax_error("guillemet non fermé");
        }
    }
}

void print_line(const struct line *l)
{
    for (int i = 0; i < l->ncmds; i++) {
        const struct cmd *c = &l->cmds[i];
        fprintf(stderr, "  cmds[%d]: argv = {", i);
        for (int j = 0; c->argv[j]; j++) fprintf(stderr, "\"%s\", ", c->argv[j]);
        fprintf(stderr, "NULL}");
        if (c->in) fprintf(stderr, ", in = \"%s\"", c->in);
        if (c->out) fprintf(stderr, ", out = \"%s\"%s", c->out, c->append ? " (ajout)" : "");
        fprintf(stderr, "\n");
    }
    if (l->background) fprintf(stderr, "  background = 1\n");
}
