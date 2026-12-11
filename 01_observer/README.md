# Observer le système

Cette partie dure 20 minutes et elle se fait sous Linux. Sous macOS, ouvrez
le Linux fourni avec `make -C docker shell` depuis la racine du dépôt, puis
`cd 01_observer`.

Compilez les programmes avec `make`. Notez vos réponses dans un fichier
`reponses.md`.

## 1. Les appels système d'un programme minuscule

```bash
strace ./hello
strace -c ./hello
```

La première commande affiche chaque appel système avec ses arguments et son
résultat. La seconde les compte.

1. Combien d'appels système fait ce programme de cinq lignes ? Lequel affiche
   le texte ?
2. À quoi servent les appels `openat`, `read` et `mmap` qui précèdent ?
3. Compilez la version statique avec `make hello_static` et refaites le
   compte. Pourquoi est-il plus petit ? Comparez la taille des deux
   exécutables avec `ls -l`.
4. Le « hello » en assembleur du TP du chapitre 3 fait deux appels système.
   Que fait donc la libc de plus avant d'appeler `main` ?
5. Comptez les appels de `ls /`, puis ceux de `python3 -c 'print("hello")'`.

## 2. La ligne `ls | wc -l` vue par le noyau

```bash
strace -f -e trace=pipe,pipe2,clone,fork,dup2,dup3,execve,wait4 sh -c 'ls / | wc -l'
```

L'option `-f` suit aussi les processus fils. L'option `-e` ne garde que les
appels cités.

6. Retrouvez dans la trace les étapes vues en cours. Quel processus crée le
   tube ? Combien de processus sont créés ? Dans quel processus se fait
   chaque duplication de descripteur ?
7. Selon votre architecture, la trace montre `pipe` ou `pipe2` et `dup2` ou
   `dup3`. Elle montre aussi `clone` à la place de `fork`. Quel appel du
   cours chacun remplace-t-il ?
8. Enlevez l'option `-e` et ajoutez `-c`. Combien d'appels système cette
   ligne demande-t-elle en tout ?

## 3. Le coût d'un appel système

```bash
./syscost
```

Le programme compare un appel de fonction ordinaire et l'appel système
`getppid`, qui ne fait presque rien dans le noyau.

9. Quel est le rapport entre les deux ? Convertissez le coût d'un appel
   système en cycles de votre processeur. Où ce coût se place-t-il dans
   l'infographie du chapitre 2 sur le coût des opérations ?

## 4. Pourquoi les entrées-sorties passent par un tampon

```bash
dd if=/dev/zero of=gros.bin bs=1M count=16
for t in 1 16 256 4096 65536 1048576; do ./cat_buf $t < gros.bin > /dev/null; done
```

`cat_buf` recopie son entrée sur sa sortie avec `read` et `write`, par blocs
de la taille donnée.

10. Tracez le débit en fonction de la taille du tampon. À partir de quelle
    taille le débit ne progresse-t-il presque plus ?
11. Quelle taille de tampon le vrai `cat` utilise-t-il ? Trouvez-la avec
    `strace cat gros.bin > /dev/null`.
12. `printf` n'appelle pas `write` à chaque fois. Expliquez pourquoi à partir
    de vos mesures.

## 5. Le noyau se raconte dans `/proc`

```bash
cat /proc/self/maps
ls -l /proc/$$/fd
head /proc/$$/status
```

13. Dans la première sortie, retrouvez le code du programme, le tas, la pile
    et la libc. Quels droits a chaque zone ?
14. Que désignent les descripteurs 0, 1 et 2 de votre shell ? Refaites la
    deuxième commande avec `> /tmp/x` à la fin, puis lisez `/tmp/x`.
