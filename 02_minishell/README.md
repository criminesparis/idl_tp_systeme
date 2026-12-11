# Écrire un mini-shell

Vous complétez `msh.c` en six étapes. Le fichier fourni lit les lignes et il
les découpe. Il vous reste à écrire la fonction `run_line`, qui les exécute.
Les étapes 1 à 4 sont attendues en séance.

```bash
make                 # compile msh
./msh                # un shell interactif, à quitter avec Ctrl-D
./msh -p             # le même, qui affiche le découpage de chaque ligne
make check ETAPE=2   # teste les étapes 1 et 2
```

## Ce qui est fourni

`parse.h` décrit le résultat du découpage. Lisez-le avant de commencer. Une
ligne devient une `struct line`, qui contient un tableau de commandes. Chaque
`struct cmd` contient ses redirections et son `argv`, prêt pour `execvp`.

```
msh$ sort < noms.txt | uniq -c > compte.txt &
  cmds[0]: argv = {"sort", NULL}, in = "noms.txt"
  cmds[1]: argv = {"uniq", "-c", NULL}, out = "compte.txt"
  background = 1
```

Les tests comparent votre shell à `sh`. Chaque fichier `tests/etapeN_*.msh`
contient des commandes. Il est donné à `msh` puis à `sh` et les sorties et
les codes de retour doivent être identiques. Lisez le fichier d'un test qui
échoue : il dit ce qu'il vérifie.

## Étape 1 : lancer une commande

Lancez `l->cmds[0]` dans un fils avec `fork` et `execvp`. Le père attend la
fin du fils avec `waitpid` et il range son code de retour dans `last_status`
grâce à `status_to_code`.

Si `execvp` échoue, le fils affiche l'erreur avec `perror` et il se termine
par `_exit(127)`. Oubliez cette ligne et lancez une commande qui n'existe
pas. Combien de shells lisent alors votre clavier ?

## Étape 2 : `cd` et `exit`

Le shell exécute lui-même ces deux commandes, sans créer de processus. `cd`
appelle `chdir` et `exit` appelle `exit` avec le code demandé, ou avec
`last_status` s'il n'y en a pas.

Avant de l'écrire, essayez `cd /tmp` avec le shell de l'étape 1. Sous Linux,
la commande est introuvable. Sous macOS, un programme `/usr/bin/cd` existe
et il réussit, mais le répertoire du shell ne change pas. Pourquoi un
programme externe ne peut-il pas changer le répertoire du shell ?

## Étape 3 : les redirections

Dans le fils, entre `fork` et `execvp`, ouvrez le fichier `c->in` en lecture
et faites-le désigner par le descripteur 0 avec `dup2`. Faites de même pour
`c->out` et le descripteur 1.

- `>` crée le fichier ou le vide, avec `O_WRONLY | O_CREAT | O_TRUNC`.
- `>>` écrit à la fin, avec `O_WRONLY | O_CREAT | O_APPEND`.
- Le troisième argument de `open` donne les droits du fichier créé. Utilisez
  `0644`.
- Fermez le descripteur rendu par `open` après le `dup2`.

Le programme lancé ne sait pas qu'il est redirigé. Vérifiez-le sous Linux
avec `sh -c 'ls -l /proc/$$/fd' > /tmp/x`, lancé depuis votre shell.

## Étape 4 : les tubes

Une ligne peut maintenant contenir plusieurs commandes. Pour chaque commande
sauf la dernière, créez un tube avec `pipe` avant le `fork`. Le fils branche
sa sortie sur le bout d'écriture de ce tube et son entrée sur le bout de
lecture du tube précédent.

Trois points demandent de l'attention.

- Lancez toutes les commandes avant d'en attendre une seule. Un tube ne
  contient que 64 Ko. Si le lecteur n'est pas lancé, l'écrivain se bloque
  quand le tube est plein.
- Chaque processus ferme les bouts de tube dont il ne se sert pas. Un
  lecteur ne voit la fin du tube que lorsque **tous** les descripteurs
  d'écriture sont fermés, y compris ceux du shell. Sinon `wc` attend pour
  toujours et le test échoue après dix secondes.
- Une redirection écrite dans la commande l'emporte sur le tube. Appliquez
  donc les redirections après le branchement des tubes.

Le code de retour de la ligne est celui de la dernière commande.

Sous Linux, comparez votre shell à `sh` avec la commande de la partie
`01_observer`, où `sh` est remplacé par `./msh` :

```bash
echo 'ls / | wc -l' | strace -f -e trace=pipe,pipe2,clone,fork,dup2,dup3,execve,wait4 ./msh
```

## Étape 5 : Ctrl-C

Lancez `sleep 100` dans votre shell et tapez Ctrl-C. Le shell meurt avec la
commande, car le terminal envoie le signal `SIGINT` à tous les processus
d'avant-plan.

- Le shell ignore ce signal avec `signal(SIGINT, SIG_IGN)`, dès le début de
  `main`.
- Un réglage « ignoré » survit à `execvp`. Chaque fils rétablit donc le
  comportement par défaut avec `signal(SIGINT, SIG_DFL)` avant son `execvp`.

## Étape 6 : l'arrière-plan

Quand `l->background` vaut 1, le shell n'attend pas la fin de la ligne et il
redonne la main tout de suite. Il affiche le pid du dernier processus sur la
sortie d'erreur.

Un fils terminé que personne n'attend reste à l'état de zombie. Avant chaque
lecture de ligne, moissonnez les fils terminés avec
`waitpid(-1, NULL, WNOHANG)`, appelé tant qu'il rend un pid. Vérifiez avec
`ps` qu'il ne reste aucun processus marqué `Z` ou `<defunct>`.

Attention à l'étape 4 : pour attendre les commandes d'avant-plan, attendez
chaque pid par son numéro. Un `wait` sans numéro peut rendre un fils
d'arrière-plan à la place.

## Pour aller plus loin

- Affichez le code de retour de la dernière commande quand l'utilisateur
  tape `echo $?`.
- Ajoutez les variables d'environnement, avec `export NOM=valeur` et `$NOM`.
- Affichez une nouvelle invite quand l'utilisateur tape Ctrl-C sur une ligne
  vide. Il faut alors un gestionnaire de signal au lieu de `SIG_IGN`.
- Ajoutez `;` pour enchaîner des commandes et `&&` pour n'exécuter la
  seconde que si la première a réussi. Il faut pour cela modifier `parse.c`.

## Déboguer

- `./msh -p` affiche le découpage de chaque ligne.
- Sous Linux, `strace -f ./msh` montre les appels système du shell et de ses
  fils. C'est le meilleur outil pour trouver un `close` oublié.
- Sous Linux, `ls -l /proc/PID/fd` montre les descripteurs ouverts d'un
  processus bloqué.
