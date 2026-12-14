#!/bin/bash
# ============================================================
# WhiteCat — préparation de la compilation sous Linux
# (Debian / Ubuntu / Raspberry Pi OS, x86_64 ou aarch64)
# ------------------------------------------------------------
# À lancer UNE fois après le clone, depuis le dossier du dépôt :
#
#   ./setup_linux.sh          # tout : paquets + RtMidi + fichiers d'exécution
#   ./setup_linux.sh --no-apt # sans installer de paquets (pas de sudo)
#
# Puis :   make -f Makefile.linux -j4
#          cd whitecatbuild/build/linux && ./Whitecat_Crossplatform
#
# 1. installe les paquets de développement (sudo apt)
# 2. télécharge RtMidi 6.0.0 (absent du dépôt) dans whitecatlib/lib/sources_of_libs/rtmidi
# 3. copie les fichiers d'exécution (polices, images, configuration...) depuis l'archive
#    Linux de la release GitHub, dans whitecatbuild/build/linux/ — sans écraser l'existant
#    (votre user/ et vos saves/ sont conservés). Le dossier lib/ de l'archive n'est pas
#    copié : l'exécutable compilé utilise les bibliothèques du système.
# Relançable sans risque.
# ============================================================

set -eu

ROOT="$(cd "$(dirname "$0")" && pwd)"
RELEASE_TAG="v0.9.1"
RELEASE_VER="0.9.1"
RTMIDI_TAG="6.0.0"

DO_APT=1
for a in "$@"; do
    case "$a" in
        --no-apt) DO_APT=0 ;;
        *) echo "Option inconnue : $a" ; exit 1 ;;
    esac
done

case "$(uname -m)" in
    x86_64)        ARCH=x86_64 ;;
    aarch64|arm64) ARCH=aarch64 ;;
    *) echo "Architecture $(uname -m) non prévue (x86_64 ou aarch64)." ; exit 1 ;;
esac

fetch() {   # fetch URL FICHIER
    if command -v curl >/dev/null 2>&1; then curl -fL --retry 2 -o "$2" "$1"
    elif command -v wget >/dev/null 2>&1; then wget -q -O "$2" "$1"
    else echo "Ni curl ni wget : installez-en un (sudo apt install curl)." ; exit 1
    fi
}

echo "== WhiteCat : préparation de la compilation ($ARCH) dans $ROOT"

# --- 1. Paquets -------------------------------------------------
if [ "$DO_APT" = 1 ]; then
    echo "-- 1/3 Paquets de développement (sudo)"
    sudo apt-get update
    sudo apt-get install -y build-essential pkg-config curl \
        libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev libsdl2-mixer-dev \
        libhpdf-dev libasound2-dev libftdi1-dev zlib1g-dev libgl-dev
else
    echo "-- 1/3 Paquets : ignoré (--no-apt)"
fi

# --- 2. RtMidi ---------------------------------------------------
RT="$ROOT/whitecatlib/lib/sources_of_libs/rtmidi"
echo "-- 2/3 RtMidi $RTMIDI_TAG"
mkdir -p "$RT"
for f in RtMidi.cpp RtMidi.h; do
    if [ -f "$RT/$f" ]; then
        echo "   [ok] $f déjà présent"
    else
        fetch "https://raw.githubusercontent.com/thestk/rtmidi/$RTMIDI_TAG/$f" "$RT/$f"
        echo "   [ok] $f téléchargé"
    fi
done

# --- 3. Fichiers d'exécution ---------------------------------------
OUT="$ROOT/whitecatbuild/build/linux"
NAME="Whitecat_Crossplatform_${RELEASE_VER}_linux_${ARCH}"
URL="https://github.com/arpschuino/whitecat_crossplateform/releases/download/$RELEASE_TAG/$NAME.tar.gz"
echo "-- 3/3 Fichiers d'exécution (release $RELEASE_TAG) -> whitecatbuild/build/linux/"
mkdir -p "$OUT"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
fetch "$URL" "$TMP/rt.tar.gz"
tar xzf "$TMP/rt.tar.gz" -C "$TMP"
SRCDIR="$TMP/$NAME"
[ -d "$SRCDIR" ] || { echo "Archive inattendue : $NAME/ introuvable." ; exit 1; }
# copie sans ecraser : --update=none (coreutils recents, ou -n avertit "non-portable") sinon -n
if cp --update=none "$0" "$TMP/.cptest" 2>/dev/null; then CP_NOCLOBBER="--update=none"; else CP_NOCLOBBER="-n"; fi
for item in "$SRCDIR"/* ; do
    base="$(basename "$item")"
    case "$base" in
        lib|Whitecat_Crossplatform) continue ;;   # bibliothèques et exe de la release : non (on compile)
    esac
    cp -r $CP_NOCLOBBER "$item" "$OUT/"
done
echo "   [ok] polices, images, configuration... copiés (rien d'existant écrasé)"

echo
echo "Terminé. Pour compiler puis lancer :"
echo "   make -f Makefile.linux -j4"
echo "   cd whitecatbuild/build/linux && ./Whitecat_Crossplatform"
echo "(install.sh, dans ce même dossier, ajoute l'icône et le raccourci au menu)"
