#!/bin/sh
# Construit l'image pour une plateforme donnée SANS buildx: le constructeur
# classique de Docker ignore --platform. On installe donc les paquets dans un
# conteneur de la bonne architecture et on le fige avec docker commit.
# Mêmes paquets que dans le Dockerfile.
# Usage: sh mkimage.sh linux/amd64 idl-sys:amd64
set -e
PLATFORM=$1; TAG=$2
docker rm -f idl-sys-build >/dev/null 2>&1 || true
docker run --platform "$PLATFORM" --name idl-sys-build debian:trixie sh -c '
  set -e
  apt-get update
  apt-get install -y --no-install-recommends \
    build-essential gdb strace ltrace procps psmisc util-linux \
    man-db manpages-dev less python3 ca-certificates
  rm -rf /var/lib/apt/lists/*'
docker commit --change 'WORKDIR /w' --change 'CMD ["bash"]' idl-sys-build "$TAG" >/dev/null
docker rm idl-sys-build >/dev/null
echo "image $TAG construite ($PLATFORM)"
