# Un Linux prêt pour les TP de programmation système.
# Construction et usage: voir le Makefile de ce répertoire.
# Contient gcc, make, gdb, strace, ltrace, ps, pstree et les pages de manuel.
# Les paquets installés sont les mêmes que dans mkimage.sh.
FROM debian:trixie
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
      build-essential gdb strace ltrace procps psmisc util-linux \
      man-db manpages-dev less python3 ca-certificates && \
    rm -rf /var/lib/apt/lists/*
WORKDIR /w
CMD ["bash"]
