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
# Prérequis : brew install dylibbundler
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

# --- bibliothèques Homebrew copiées dans Frameworks, chemins réécrits ---
dylibbundler -od -b -cd \
    -x "$APP/Contents/MacOS/Whitecat_Crossplatform" \
    -d "$APP/Contents/Frameworks" \
    -p @executable_path/../Frameworks/

# SDL2 de Homebrew peut être "sdl2-compat", qui charge SDL3 à l'exécution (dlopen) :
# dylibbundler ne le voit pas, on le copie à côté.
BREW="$(brew --prefix)"
for l in "$BREW"/lib/libSDL3.0.dylib; do
    [ -f "$l" ] || continue
    cp -L "$l" "$APP/Contents/Frameworks/"
    install_name_tool -id "@rpath/$(basename "$l")" "$APP/Contents/Frameworks/$(basename "$l")" 2>/dev/null || true
    echo "SDL3 copié (sdl2-compat)"
done

# signature ad hoc (obligatoire sur Apple Silicon après modification des binaires)
codesign --force --deep -s - "$APP"

echo "== Contenu de Frameworks :"; ls "$APP/Contents/Frameworks"
echo "== Version minimale de macOS (exe) : ${MINOS:-?}"
for l in "$APP"/Contents/Frameworks/*.dylib; do
    m=$(otool -l "$l" | awk '/LC_BUILD_VERSION/{f=1} f&&/minos/{print $2; exit}')
    echo "   $(basename "$l") : minos $m"
done
echo "== Bibliothèques encore liées hors du paquet :"
otool -L "$APP/Contents/MacOS/Whitecat_Crossplatform" "$APP"/Contents/Frameworks/*.dylib | grep -E "^\s+/(opt|usr/local)" || echo "   aucune"

cd "$STAGE"
ditto -c -k --keepParent "$NAME" "$OUTDIR/$NAME.zip"
rm -rf "$STAGE"
ls -la "$OUTDIR/$NAME.zip"
