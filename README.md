# Travaux pratiques du chapitre 4 : programmation système

Ce dépôt contient les TP du chapitre « programmation système » du cours
*Introduction au développement logiciel* (Mines Paris, PSL). Les transparents
sont sur
[la page du cours](https://www.cri.minesparis.psl.eu/people/silber/cours/2026/idl/).

Le cours a répondu à une question : que fait la machine quand on tape
`ls | wc -l` dans un shell ? Le TP vous fait d'abord observer la réponse sur
un vrai système, puis écrire le programme qui exécute cette ligne.

## Déroulé de la séance

| Durée | Partie | Ce que vous faites |
|---|---|---|
| 20 min | [`01_observer`](01_observer) | Vous regardez les appels système de programmes réels avec `strace` et vous mesurez ce qu'ils coûtent. |
| 60 min | [`02_minishell`](02_minishell) | Vous écrivez un shell en C, en six étapes testées. Les étapes 1 à 4 sont attendues en séance. |
| ensuite | [`03_memoire`](03_memoire) | Vous observez l'allocation paresseuse et vous comparez `read` et `mmap`. |
| ensuite | [`04_conteneur`](04_conteneur) | Vous lancez un processus dans ses propres namespaces et vous lui donnez sa propre racine. |

## Ce qu'il faut installer

Il faut un compilateur C, `make` et Python 3. Le
[guide d'installation](https://github.com/criminesparis/idl_tp_materiel/blob/main/INSTALL.md)
du TP du chapitre 2 décrit leur installation sous macOS, sous Linux et sous
Windows avec WSL2.

Le mini-shell se compile et se teste sur votre machine, quel que soit son
système. Les parties `01_observer` et `04_conteneur` demandent Linux, car
`strace`, `/proc` et les namespaces n'existent pas sous macOS.

- Sous Linux et sous WSL2, installez `strace` avec `sudo apt install strace`.
- Sous macOS, le répertoire [`docker`](docker) fournit un Linux tout prêt. La
  commande `make -C docker shell` l'ouvre avec ce dépôt monté dans `/w`.

## Mémento des appels système

Chaque appel a sa page de manuel dans la section 2, comme `man 2 fork`.

| Appel | Ce qu'il fait | Ce qu'il rend |
|---|---|---|
| `fork()` | Il duplique le processus. | 0 dans le fils, le pid du fils dans le père et -1 en cas d'erreur |
| `execvp(nom, argv)` | Il remplace le programme du processus par `nom`, cherché dans le `PATH`. | Il ne revient pas, sauf en cas d'erreur. |
| `waitpid(pid, &status, 0)` | Il attend la fin du fils `pid`. | Le pid du fils, avec son code de retour dans `status` |
| `_exit(n)` | Il termine le processus avec le code `n`. | Il ne revient pas. |
| `chdir(chemin)` | Il change le répertoire courant du processus. | 0, ou -1 en cas d'erreur |
| `open(chemin, drapeaux, droits)` | Il ouvre un fichier. | Un descripteur, ou -1 en cas d'erreur |
| `close(fd)` | Il ferme un descripteur. | 0, ou -1 en cas d'erreur |
| `dup2(fd, n)` | Il fait désigner par `n` le même fichier ouvert que `fd`. | `n`, ou -1 en cas d'erreur |
| `pipe(p)` | Il crée un tube. `p[0]` sert à lire et `p[1]` à écrire. | 0, ou -1 en cas d'erreur |
| `signal(SIGINT, SIG_IGN)` | Il fait ignorer le signal de Ctrl-C. `SIG_DFL` rétablit le comportement par défaut. | L'ancien réglage |

Après un appel qui échoue, `perror("message")` affiche la raison de l'échec.

## Rendu

Le rendu est un *patch* sur ce dépôt, obtenu avec `git diff` et envoyé par
courriel à votre enseignant. Il ne doit contenir aucun fichier binaire.
