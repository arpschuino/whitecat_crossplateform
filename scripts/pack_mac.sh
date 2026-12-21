#!/bin/bash
# ============================================================
# WhiteCat — empaquetage macOS (binaire universel : Apple Silicon + Intel)
# ------------------------------------------------------------
#   scripts/pack_mac.sh NOM_DU_PAQUET DOSSIER_RUNTIME [LIBELLE]
#
# Produit whitecatbuild/release/NOM_DU_PAQUET.dmg (image disque classique) contenant :
#   WhiteCat.app        application AUTONOME : bibliothèques dans Contents/Frameworks,
#                       fichiers d'exécution (Fonts, gfx, doc, user, saves...) dans
#                       Contents/Resources/whitecat ; au lancement, WhiteCat les copie dans
#                       ~/Documents/WhiteCat (dossier de travail, cf. wc_platform.h)
#   Applications        raccourci : on glisse WhiteCat.app dessus
#   LISEZMOI_MAC.txt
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
APP="$D/WhiteCat-0.10.app"   # 0.10 : nom distinct, cohabite avec la 0.9.2 dans Applications
RT="$APP/Contents/Resources/whitecat"      # fichiers d'exécution livrés
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Frameworks" "$RT" "$OUTDIR"

# --- fichiers d'exécution (sans ce qui est propre à Linux) ---
for item in "$BASE"/*; do
    b=$(basename "$item")
    case "$b" in lib|Whitecat_Crossplatform|whitecat.log|*.sh|*.desktop|README_LINUX.txt) continue ;; esac
    cp -R "$item" "$RT/"
done
# complements propres a cette branche (ex. 0.10 : fixtures/, user/, gelatines) par-dessus le runtime de base
[ -d "$ROOT/scripts/runtime/overlay" ] && cp -R "$ROOT/scripts/runtime/overlay/." "$RT/"
# derniere sauvegarde vierge (chargee au demarrage)
rm -rf "$RT/saves/last_save"; mkdir -p "$RT/saves"
tar xzf "$ROOT/scripts/runtime/last_save.tar.gz" -C "$RT/saves"
for f in "$RT"/ressources/gel_list_*order.txt; do
    [ -f "$f" ] && sed -i '' 's/^\(GamColor	365	Warm_Straw	247	222	\)285	/\1185	/' "$f"
done
rm -rf "$RT/doc"; cp -R "$ROOT/doc" "$RT/doc"
# exemples Arduino regroupes dans un zip (noms tres longs)
if [ -d "$RT/ressources/arduino" ]; then
    (cd "$RT/ressources" && zip -qr arduino.zip arduino && rm -rf arduino)
fi
cp "$ROOT/scripts/LISEZMOI_MAC.txt" "$D/LISEZMOI_MAC.txt"
sed -i '' "1s|.*|WhiteCat $LABEL — macOS (Apple Silicon et Intel)|" "$D/LISEZMOI_MAC.txt"

# --- application ---
cp "$EXE" "$APP/Contents/MacOS/Whitecat_Crossplatform"
strip "$APP/Contents/MacOS/Whitecat_Crossplatform" || true

# icône depuis gfx/logo.png
if [ -f "$RT/gfx/logo.png" ]; then
    IS="$STAGE/whitecat.iconset"; mkdir -p "$IS"
    for s in 16 32 128 256 512; do
        sips -z $s $s "$RT/gfx/logo.png" --out "$IS/icon_${s}x${s}.png" >/dev/null
        sips -z $((s*2)) $((s*2)) "$RT/gfx/logo.png" --out "$IS/icon_${s}x${s}@2x.png" >/dev/null
    done
    iconutil -c icns "$IS" -o "$APP/Contents/Resources/whitecat.icns" || echo "icône non créée"
fi

# binaire universel : la version minimale est la plus petite des architectures (Intel 10.13, Apple Silicon 11.0)
EXEBIN="$APP/Contents/MacOS/Whitecat_Crossplatform"
MINOS=$(for a in $(lipo -archs "$EXEBIN"); do otool -arch "$a" -l "$EXEBIN" | awk '/LC_BUILD_VERSION|LC_VERSION_MIN_MACOSX/{f=1} f&&/minos|^ *version/{print $2; exit}'; done | sort -V | head -1)
echo "== Architectures : $(lipo -archs "$EXEBIN")"
cat > "$APP/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key>               <string>WhiteCat 0.10</string>
    <key>CFBundleDisplayName</key>        <string>WhiteCat 0.10</string>
    <key>CFBundleIdentifier</key>         <string>fr.arpschuino.whitecat010</string>
    <key>CFBundleExecutable</key>         <string>Whitecat_Crossplatform</string>
    <key>CFBundleIconFile</key>           <string>whitecat</string>
    <key>CFBundlePackageType</key>        <string>APPL</string>
    <key>CFBundleShortVersionString</key> <string>$LABEL</string>
    <key>CFBundleVersion</key>            <string>$LABEL</string>
    <key>LSMinimumSystemVersion</key>     <string>${MINOS:-11.0}</string>
    <key>NSHighResolutionCapable</key>    <false/>
    <key>NSLocalNetworkUsageDescription</key> <string>WhiteCat sends and receives Art-Net (DMX over the network).</string>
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

# --- image disque : WhiteCat.app + raccourci Applications + LISEZMOI ---
ln -s /Applications "$D/Applications"
rm -f "$OUTDIR/$NAME.dmg"
hdiutil create -volname "WhiteCat $LABEL" -srcfolder "$D" -ov -format UDZO "$OUTDIR/$NAME.dmg" >/dev/null
rm -rf "$STAGE"
ls -la "$OUTDIR/$NAME.dmg"
