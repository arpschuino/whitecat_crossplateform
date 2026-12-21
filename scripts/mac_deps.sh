#!/bin/bash
# ============================================================
# WhiteCat — dépendances macOS, compatibles avec les anciens macOS
# ------------------------------------------------------------
#   scripts/mac_deps.sh [DOSSIER]      (défaut : whitecatlib/mac)
#
# - SDL2, SDL2_ttf, SDL2_image, SDL2_mixer : frameworks OFFICIELS (libsdl.org,
#   releases GitHub). Ils embarquent leurs propres dépendances (freetype,
#   harfbuzz, codecs...) et fonctionnent sur les anciens macOS.
# - libharu (export PDF) : compilée en statique pour macOS $MACOSX_DEPLOYMENT_TARGET.
# Résultat :
#   DOSSIER/Frameworks/SDL2*.framework
#   DOSSIER/include/SDL2/*.h      (en-têtes des 4 frameworks réunis : <SDL2/SDL_ttf.h>...)
#   DOSSIER/include/hpdf*.h, DOSSIER/lib/libhpdf.a
# Prérequis : cmake, curl ; GH_TOKEN facultatif (évite la limite de l'API GitHub)
# ============================================================
set -eu

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEPS="${1:-$ROOT/whitecatlib/mac}"
export MACOSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-10.13}"   # le plus ancien accepte par les outils Apple actuels
HARU_TAG="v2.4.5"
mkdir -p "$DEPS/Frameworks" "$DEPS/include/SDL2" "$DEPS/lib"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

api() {
    if [ -n "${GH_TOKEN:-}" ]; then curl -fsSL -H "Authorization: Bearer $GH_TOKEN" "$1"
    else curl -fsSL "$1"; fi
}

# dernière release 2.x d'un dépôt libsdl-org -> URL du .dmg
sdl_dmg_url() {   # sdl_dmg_url DEPOT NOM
    api "https://api.github.com/repos/libsdl-org/$1/releases?per_page=40" \
      | grep -oE "\"browser_download_url\": *\"[^\"]*/$2-2\.[0-9]+\.[0-9]+\.dmg\"" \
      | head -1 | sed -E 's/.*"(https[^"]*)"/\1/'
}

for pair in SDL:SDL2 SDL_ttf:SDL2_ttf SDL_image:SDL2_image SDL_mixer:SDL2_mixer; do
    repo="${pair%%:*}"; name="${pair##*:}"
    if [ -d "$DEPS/Frameworks/$name.framework" ]; then echo "[ok] $name déjà présent"; continue; fi
    url="$(sdl_dmg_url "$repo" "$name")"
    [ -n "$url" ] || { echo "ERREUR : dmg $name introuvable"; exit 1; }
    echo "-- $name : $url"
    curl -fsSL -o "$TMP/$name.dmg" "$url"
    mnt="$TMP/mnt_$name"; mkdir -p "$mnt"
    hdiutil attach -quiet -nobrowse -readonly -mountpoint "$mnt" "$TMP/$name.dmg"
    fw="$(find "$mnt" -maxdepth 4 -type d -name "$name.framework" | grep -v xcframework | head -1)"
    if [ -z "$fw" ]; then   # dmg récents : seulement un .xcframework -> tranche macOS
        fw="$(find "$mnt" -maxdepth 5 -type d -path "*macos*" -name "$name.framework" | head -1)"
    fi
    [ -n "$fw" ] || { echo "ERREUR : $name.framework absent du dmg"; ls -R "$mnt" | head -40; exit 1; }
    cp -R "$fw" "$DEPS/Frameworks/"
    hdiutil detach -quiet "$mnt"
done
for name in SDL2 SDL2_ttf SDL2_image SDL2_mixer; do
    cp -f "$DEPS/Frameworks/$name.framework/Headers/"*.h "$DEPS/include/SDL2/"
done

# --- libharu (statique, sans PNG) ---
if [ ! -f "$DEPS/lib/libhpdf.a" ]; then
    echo "-- libharu $HARU_TAG"
    curl -fsSL -o "$TMP/haru.tar.gz" "https://github.com/libharu/libharu/archive/refs/tags/$HARU_TAG.tar.gz"
    tar xzf "$TMP/haru.tar.gz" -C "$TMP"
    cmake -S "$TMP"/libharu-* -B "$TMP/haru_build" \
        -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_SHARED_LIBS=OFF \
        -DCMAKE_DISABLE_FIND_PACKAGE_PNG=ON \
        -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOSX_DEPLOYMENT_TARGET" \
        -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" \
        -DCMAKE_INSTALL_PREFIX="$DEPS" >/dev/null
    cmake --build "$TMP/haru_build" -j4 >/dev/null
    cmake --install "$TMP/haru_build" >/dev/null
    # selon les versions, la lib statique s'appelle libhpdf.a ou libhpdfs.a
    [ -f "$DEPS/lib/libhpdf.a" ] || cp "$DEPS"/lib/libhpdf*.a "$DEPS/lib/libhpdf.a"
fi
echo "[ok] dépendances macOS dans $DEPS (cible macOS $MACOSX_DEPLOYMENT_TARGET)"
ls "$DEPS/Frameworks" "$DEPS/lib"
