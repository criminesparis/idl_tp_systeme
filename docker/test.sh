#!/bin/sh
# Test de fumée, à lancer dans le conteneur avec le dépôt monté sur /w.
# Il compile chaque partie, il lance ce qui peut l'être sans clavier, puis il
# nettoie. Le mini-shell fourni est un squelette: ses tests échouent tant que
# run_line n'est pas écrite. Si un mini-shell complet est donné en argument,
# il est testé à sa place.
set -u
cd /w
fail=0
echo "### $(uname -m), $(gcc --version | head -1)"

echo "--- 01_observer"
make -s -C 01_observer all hello_static || fail=1
if ! strace -o /dev/null true 2>/dev/null; then
  echo "strace ne fonctionne pas ici, ce qui arrive sous émulation"
  fail=1
fi
echo "hello: $(strace -c ./01_observer/hello 2>&1 >/dev/null | tail -1 | awk '{print $(NF-2)}') appels système comptés par strace"
echo "ligne ls | wc -l: $(strace -f -c sh -c 'ls / | wc -l' 2>&1 >/dev/null | tail -1 | awk '{print $(NF-2)}') appels système"
strace -f -e trace=pipe,pipe2,clone,fork,dup2,dup3,execve,wait4 sh -c 'ls / | wc -l' 2>&1 | grep -c "execve(" | sed 's/^/execve vus dans la trace: /'
./01_observer/syscost | tr '\n' ' '; echo
dd if=/dev/zero of=/tmp/gros.bin bs=1M count=4 2>/dev/null
./01_observer/cat_buf 4096 < /tmp/gros.bin > /dev/null
make -s -C 01_observer clean

echo "--- 02_minishell"
make -s -C 02_minishell || fail=1
echo 'sort < a | uniq -c > b &' | ./02_minishell/msh -p 2>&1 | head -3
if [ $# -ge 1 ]; then
  python3 02_minishell/tests/run.py "$1" 6 || fail=1
fi
make -s -C 02_minishell clean

echo "--- 03_memoire"
make -s -C 03_memoire || fail=1
./03_memoire/paresseux | tail -1
make -s -C 03_memoire clean

echo "--- 04_conteneur"
make -s -C 04_conteneur || fail=1
./04_conteneur/conteneur sh -c 'echo "dans le conteneur: pid $$ sur $(hostname)"' || fail=1
make -s -C 04_conteneur clean

[ $fail -eq 0 ] && echo "### tout va bien" || echo "### ÉCHEC"
exit $fail
