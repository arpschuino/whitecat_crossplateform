#!/bin/bash
# ============================================================
# WhiteCat — empaquetage macOS (Apple Silicon)
# ------------------------------------------------------------
#   scripts/pack_mac.sh NOM_DU_PAQUET DOSSIER_RUNTIME [LIBELLE]
#
# Produit whitecatbuild/release/NOM_DU_PAQUET.zip contenant :
#   NOM_DU_PAQUET/WhiteCat.app        l'application (bibliothèques dans Contents/Frameworks)
#   NOM_DU_PAQUET/Fonts, gfx, user, saves, doc...   fichiers d'exécution, À CÔTÉ du .app
#   (WhiteCat cherche ses fichiers dans le dossier qui contient le .app)
# Prérequis : scripts/mac_deps.sh (frameworks SDL2 + libharu), puis make -f Makefile.linux
# ============================================================
set -eu

NAME="$1"
BASE="$2"
LABEL="${3:-$NAME}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EXE="$ROOT/whitecatbuild/build/mac/Whitecat_Crossplatform"
OUTDIR="$ROOT/whitecatbuild/release"
STAGE="$(mktemp -d)"
D="$STAGE/$NAME"
APP="$D/WhiteCat.app"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Frameworks" "$APP/Contents/Resources" "$OUTDIR"

# --- fichiers d'exécution (sans ce qui est propre à Linux) ---
for item in "$BASE"/*; do
    b=$(basename "$item")
    case "$b" in lib|Whitecat_Crossplatform|whitecat.log|*.sh|*.desktop|README_LINUX.txt) continue ;; esac
    cp -R "$item" "$D/"
done
rm -rf "$D/saves/last_save"
for f in "$D"/ressources/gel_list_*order.txt; do
    [ -f "$f" ] && sed -i '' 's/^\(GamColor	365	Warm_Straw	247	222	\)285	/\1185	/' "$f"
done
rm -rf "$D/doc"; cp -R "$ROOT/doc" "$D/doc"
cp "$ROOT/scripts/LISEZMOI_MAC.txt" "$D/LISEZMOI_MAC.txt"
sed -i '' "1s|.*|WhiteCat $LABEL — macOS (Apple Silicon)|" "$D/LISEZMOI_MAC.txt"

# --- application ---
cp "$EXE" "$APP/Contents/MacOS/Whitecat_Crossplatform"
strip "$APP/Contents/MacOS/Whitecat_Crossplatform" || true

# icône depuis gfx/logo.png
if [ -f "$D/gfx/logo.png" ]; then
    IS="$STAGE/whitecat.iconset"; mkdir -p "$IS"
    for s in 16 32 128 256 512; do
        sips -z $s $s "$D/gfx/logo.png" --out "$IS/icon_${s}x${s}.png" >/dev/null
        sips -z $((s*2)) $((s*2)) "$D/gfx/logo.png" --out "$IS/icon_${s}x${s}@2x.png" >/dev/null
    done
    iconutil -c icns "$IS" -o "$APP/Contents/Resources/whitecat.icns" || echo "icône non créée"
fi

MINOS=$(otool -l "$APP/Contents/MacOS/Whitecat_Crossplatform" | awk '/LC_BUILD_VERSION/{f=1} f&&/minos/{print $2; exit}')
cat > "$APP/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key>               <string>WhiteCat</string>
    <key>CFBundleDisplayName</key>        <string>WhiteCat</string>
    <key>CFBundleIdentifier</key>         <string>fr.arpschuino.whitecat</string>
    <key>CFBundleExecutable</key>         <string>Whitecat_Crossplatform</string>
    <key>CFBundleIconFile</key>           <string>whitecat</string>
    <key>CFBundlePackageType</key>        <string>APPL</string>
    <key>CFBundleShortVersionString</key> <string>$LABEL</string>
    <key>CFBundleVersion</key>            <string>$LABEL</string>
    <key>LSMinimumSystemVersion</key>     <string>${MINOS:-11.0}</string>
    <key>NSHighResolutionCapable</key>    <false/>
</dict>
</plist>
EOF

# --- frameworks SDL2 officiels (scripts/mac_deps.sh) dans Contents/Frameworks ---
MAC_DEPS="${MAC_DEPS:-$ROOT/whitecatlib/mac}"
for fw in SDL2 SDL2_ttf SDL2_image SDL2_mixer; do
    cp -R "$MAC_DEPS/Frameworks/$fw.framework" "$APP/Contents/Frameworks/"
done

# signature ad hoc (obligatoire sur Apple Silicon après modification des binaires)
codesign --force --deep -s - "$APP"

echo "== Contenu de Frameworks :"; ls "$APP/Contents/Frameworks"
echo "== Version minimale de macOS (exe) : ${MINOS:-?}"
for fw in "$APP"/Contents/Frameworks/*.framework; do
    n=$(basename "$fw" .framework)
    m=$(otool -l "$fw/$n" | awk '/LC_BUILD_VERSION|LC_VERSION_MIN_MACOSX/{f=1} f&&/minos|version/{print $2; exit}')
    echo "   $n : macOS minimum $m"
done
echo "== Bibliothèques encore liées hors du paquet :"
otool -L "$APP/Contents/MacOS/Whitecat_Crossplatform" | grep -E "^\s+/(opt|usr/local)" || echo "   aucune"
otool -L "$APP/Contents/MacOS/Whitecat_Crossplatform"

cd "$STAGE"
ditto -c -k --keepParent "$NAME" "$OUTDIR/$NAME.zip"
rm -rf "$STAGE"
ls -la "$OUTDIR/$NAME.zip"
