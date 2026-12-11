# Un conteneur en soixante lignes

Ce prolongement se fait sous Linux et en tant que root, car la création d'un
namespace est une opération privilégiée. Sous macOS et pour ne rien risquer
sur votre machine, utilisez le Linux fourni, lancé avec les droits
nécessaires :

```bash
make -C docker shell-priv      # depuis la racine du dépôt
cd 04_conteneur && make
./conteneur sh
```

`conteneur.c` lance une commande avec `clone`, la forme générale de `fork`.
Les drapeaux `CLONE_NEWPID`, `CLONE_NEWUTS` et `CLONE_NEWNS` donnent au fils
ses propres numéros de processus, son propre nom de machine et ses propres
points de montage.

## Observer

1. Dans le conteneur, lancez `ps -ef`, `hostname` et `echo $$`. Que voit le
   shell du conteneur ?
2. Le programme affiche le pid du conteneur vu de l'extérieur. Depuis un
   autre terminal, lancé avec `docker exec -it NOM bash`, retrouvez ce
   processus avec `ps -ef`. Est-ce un processus particulier ?
3. Changez le nom de machine dans le conteneur. Le nom de l'hôte a-t-il
   changé ?
4. Retirez le montage de `/proc` et recompilez. Que répond alors `ps -ef`
   dans le conteneur ? Que montre `ls /proc` ? Pourquoi ?
5. Retirez `CLONE_NEWPID`. Quel est le pid du shell ?

## Lui donner ses propres fichiers

Le conteneur voit encore tous les fichiers de la machine. Donnez-lui une
autre racine.

6. Préparez une petite arborescence avec un shell statique :

   ```bash
   apt-get update && apt-get install -y busybox-static
   mkdir -p racine/bin racine/proc
   cp /bin/busybox racine/bin/
   for c in sh ls ps cat echo hostname; do ln -s busybox racine/bin/$c; done
   ```

7. À l'endroit marqué « À FAIRE » dans `conteneur.c`, appelez
   `chroot("racine")` puis `chdir("/")`, avant le montage de `/proc`. Lancez
   `./conteneur /bin/sh`. Que voit le conteneur avec `ls /` ?
8. Docker fait la même chose avec une image, soit une archive de fichiers
   qui sert de racine. Que lui manque-t-il encore pour limiter la mémoire et
   le temps de calcul du conteneur ?
