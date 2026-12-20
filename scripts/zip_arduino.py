# Regroupe le dossier ressources/arduino/ d'un paquet WhiteCat dans ressources/arduino.zip.
# Les exemples Arduino ont des noms tres longs : decompresses sous Windows dans un dossier un peu
# profond (Telechargements...), ils depassent la limite de 260 caracteres (erreur 0x80010135).
# WhiteCat n'utilise pas ces fichiers (programmes a charger dans une carte Arduino).
#
#   python scripts/zip_arduino.py DOSSIER_DU_PAQUET
import os, shutil, sys, zipfile

root = sys.argv[1]
src = os.path.join(root, 'ressources', 'arduino')
dst = os.path.join(root, 'ressources', 'arduino.zip')
if not os.path.isdir(src):
    print('rien a faire :', src, 'absent')
    sys.exit(0)
n = 0
with zipfile.ZipFile(dst, 'w', zipfile.ZIP_DEFLATED) as z:
    for d, _, files in os.walk(src):
        for f in files:
            full = os.path.join(d, f)
            arc = os.path.relpath(full, os.path.join(root, 'ressources'))   # arduino/...
            z.write(full, arc)
            n += 1
shutil.rmtree(src)
print('ressources/arduino.zip :', n, 'fichiers')
