#!/bin/bash
# ============================================================
# WhiteCat — empaquetage Linux (x86_64 ou aarch64 / Raspberry Pi)
# ------------------------------------------------------------
#   scripts/pack_linux.sh NOM_DU_PAQUET DOSSIER_RUNTIME
#
#   NOM_DU_PAQUET   ex. Whitecat_0.9.2_linux_aarch64
#   DOSSIER_RUNTIME fichiers d'exécution d'une release précédente
#                   (Fonts/, gfx/, user/, ressources/... ; lib/ et exe ignorés)
#
# L'exécutable compilé (make -f Makefile.linux) est pris dans
# whitecatbuild/build/linux/. Les bibliothèques qu'il utilise sont copiées
# dans lib/ (sauf celles qui doivent venir du système : libc, GL, X11,
# Wayland, ALSA...). Le doc/ du dépôt est ajouté.
# Résultat : whitecatbuild/release/NOM_DU_PAQUET.tar.gz
# ============================================================
set -eu

NAME="$1"
BASE="$2"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EXE="$ROOT/whitecatbuild/build/linux/Whitecat_Crossplatform"
OUTDIR="$ROOT/whitecatbuild/release"
STAGE="$(mktemp -d)"
D="$STAGE/$NAME"
mkdir -p "$D/lib" "$OUTDIR"

# --- fichiers d'exécution (sans lib/, exe, log, dernière sauvegarde) ---
for item in "$BASE"/*; do
    b=$(basename "$item")
    case "$b" in lib|Whitecat_Crossplatform|whitecat.log) continue ;; esac
    cp -r "$item" "$D/"
done
# complements propres a cette branche (ex. 0.10 : fixtures/, user/, gelatines) par-dessus le runtime de base
[ -d "$ROOT/scripts/runtime/overlay" ] && cp -r "$ROOT/scripts/runtime/overlay/." "$D/"
# derniere sauvegarde vierge (chargee au demarrage ; sans elle : "Error opening file memories...")
rm -rf "$D/saves/last_save"; mkdir -p "$D/saves"
tar xzf "$ROOT/scripts/runtime/last_save.tar.gz" -C "$D/saves"

# correction de données : GamColor 365 Warm_Straw (bleu 285 -> 185)
for f in "$D"/ressources/gel_list_*order.txt; do
    [ -f "$f" ] && sed -i 's/^\(GamColor\t365\tWarm_Straw\t247\t222\t\)285\t/\1185\t/' "$f"
done

# exemples Arduino regroupes dans un zip (noms tres longs : chemins > 260 caracteres sous Windows)
if [ -d "$D/ressources/arduino" ]; then
    (cd "$D/ressources" && zip -qr arduino.zip arduino && rm -rf arduino)
fi

# documentation à jour depuis le dépôt
rm -rf "$D/doc"
cp -r "$ROOT/doc" "$D/doc"

# en-tête du README : version et architecture de ce paquet
ARCH="$(uname -m)"
LABEL="${3:-$NAME}"
if [ -f "$D/README_LINUX.txt" ]; then
    if [ "$ARCH" = aarch64 ]; then
        FR="Console d'éclairage scénique. Linux 64 bits ARM (Raspberry Pi OS Bookworm, Pi 4 ou 5 conseillé)."
        EN="Stage lighting console. Linux 64-bit ARM (Raspberry Pi OS Bookworm, Pi 4 or 5 recommended)."
    else
        FR="Console d'éclairage scénique. Linux 64 bits (x86_64), Ubuntu 22.04 / Debian 12 ou plus récent."
        EN="Stage lighting console. Linux 64-bit (x86_64), Ubuntu 22.04 / Debian 12 or newer."
    fi
    sed -i "1s|.*|WhiteCat $LABEL — Linux $ARCH|; 2s|.*|=================================================|; 4s|.*|$FR|; 5s|.*|$EN|" "$D/README_LINUX.txt"
fi

# --- exécutable ---
cp "$EXE" "$D/Whitecat_Crossplatform"
strip -s "$D/Whitecat_Crossplatform"
chmod +x "$D/Whitecat_Crossplatform" "$D"/*.sh

# --- bibliothèques embarquées ---
SKIP='linux-vdso|ld-linux|/libc\.so|/libm\.so|/libdl\.so|/libpthread|/librt\.so|/libresolv|/libstdc\+\+|/libgcc_s|/libGL|/libEGL|/libOpenGL|/libX|/libxcb|/libwayland|/libdrm|/libgbm|/libasound|/libudev|/libdbus|/libsystemd|/libxkbcommon|/libdecor|/libffi|/libexpat|/libvulkan'
ldd "$D/Whitecat_Crossplatform" | awk '/=> \//{print $3}' | grep -Ev "$SKIP" | while read -r l; do cp -L "$l" "$D/lib/"; done
# certaines bibliothèques (ex. libpulse) portent un RUNPATH vers un dossier du système,
# qui court-circuite le $ORIGIN/lib de l'exe : chacune cherche désormais ses voisines dans lib/
if command -v patchelf >/dev/null 2>&1; then
    for l in "$D"/lib/*; do patchelf --set-rpath '$ORIGIN' "$l"; done
else
    echo "ATTENTION : patchelf absent, RUNPATH des bibliothèques non corrigé"
fi

echo "Bibliothèques manquantes :"
LD_LIBRARY_PATH="$D/lib" ldd "$D/Whitecat_Crossplatform" | grep "not found" || echo "  aucune"
echo "lib/ : $(ls "$D/lib" | wc -l) fichiers"

cd "$STAGE"
tar czf "$OUTDIR/$NAME.tar.gz" "$NAME"
rm -rf "$STAGE"
ls -la "$OUTDIR/$NAME.tar.gz"
