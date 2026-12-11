# Un Linux pour les TP, avec le dépôt monté dans /w.
#   make -C docker shell        ouvre un shell Linux
#   make -C docker shell-priv   le même avec les droits de créer des namespaces
#   make -C docker test         compile et essaie tout ce qui peut l'être
# PLATFORM choisit une autre architecture, comme PLATFORM=linux/amd64 sur un
# Mac Apple Silicon. L'image tourne alors en émulation, plus lentement.
ROOT := $(abspath ..)
PLATFORM ?=
TAG := $(if $(PLATFORM),idl-sys:$(notdir $(PLATFORM)),idl-sys:latest)
RUN := docker run --rm $(if $(PLATFORM),--platform $(PLATFORM)) -v "$(ROOT)":/w

# Sans buildx, docker build ignore --platform. mkimage.sh installe alors les
# paquets dans un conteneur de la bonne architecture et il le fige.
image:
ifeq ($(PLATFORM),)
	docker build -t $(TAG) .
else
	sh mkimage.sh $(PLATFORM) $(TAG)
endif

shell: image
	$(RUN) -it $(TAG)

shell-priv: image
	$(RUN) -it --privileged $(TAG)

test: image
	$(RUN) --privileged $(TAG) sh docker/test.sh

.PHONY: image shell shell-priv test
