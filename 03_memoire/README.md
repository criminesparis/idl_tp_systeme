# La mémoire virtuelle à l'œuvre

Ce prolongement se fait sur votre machine, quel que soit son système.
Compilez avec `make`.

## 1. Allouer n'est pas occuper

```bash
./paresseux
./paresseux 64
```

Le programme demande 1 Go avec `malloc`, puis il écrit un octet dans chaque
page. Avec un argument `N`, il n'écrit que dans une page sur `N`.

1. Combien de mémoire physique le processus occupe-t-il après le `malloc` ?
   Combien après les écritures ?
2. Combien de fautes de page les écritures provoquent-elles ? Retrouvez ce
   nombre à partir de la taille d'une page.
3. Avec `./paresseux 64`, quelle mémoire le processus occupe-t-il ? Qu'en
   concluez-vous sur ce que rend `malloc` ?
4. Lancez `./promesses 64 1`, qui fait 64 allocations de 1 Go sans y écrire.
   Combien réussissent ? Votre machine a-t-elle 64 Go de mémoire ? Lancez
   ensuite `./promesses 1 1024`, qui demande 1 To d'un coup.
5. Comparez avec un camarade dont la machine a un autre système. Les pages
   ont-elles la même taille ?

## 2. `read` ou `mmap`

```bash
make gros.txt
./compte gros.txt
./compte gros.txt
```

Le programme compte les lignes d'un fichier de 192 Mo, d'abord avec `read`
dans un tampon de 64 Ko, puis avec `mmap`.

6. Lequel est le plus rapide sur votre machine ? La seconde exécution
   est-elle plus rapide que la première ? Pourquoi ?
7. Avec `read`, le noyau recopie chaque octet dans le tampon du programme.
   Que fait-il avec `mmap` ?
8. Sous Linux, comptez les appels système des deux méthodes avec
   `strace -c ./compte gros.txt`.
