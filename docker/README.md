# Un Linux pour les TP, avec Docker

Les parties `01_observer` et `04_conteneur` demandent Linux. Sous macOS, ce
répertoire fournit un Linux tout prêt, à condition d'avoir Docker (Docker
Desktop ou Colima). Sous Linux et sous WSL2, vous n'en avez pas besoin.

L'image contient gcc, make, gdb, strace, ltrace, ps, pstree et les pages de
manuel.

```bash
make -C docker shell        # un shell Linux, ce dépôt monté dans /w
make -C docker shell-priv   # le même, avec le droit de créer des namespaces
```

Les fichiers modifiés dans le conteneur sont ceux de votre dépôt. Un
exécutable compilé sous macOS ne tourne pas sous Linux : faites `make clean`
dans une partie quand vous changez de système.

`make -C docker test` compile chaque partie dans le conteneur et il lance ce
qui peut l'être sans clavier. L'enseignant s'en sert avant de publier une
modification.

La variable `PLATFORM` choisit une autre architecture que celle de la
machine, comme `make -C docker shell PLATFORM=linux/amd64` sur un Mac Apple
Silicon. Le conteneur tourne alors en émulation. Les programmes se compilent
et le mini-shell fonctionne, mais `strace` et les namespaces ne fonctionnent
pas sous émulation. Gardez donc l'architecture de votre machine pour les
parties `01_observer` et `04_conteneur`.
