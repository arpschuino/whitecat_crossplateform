# Regenere doc/trichromie_correspondances(.html/_eng) depuis ressources/gel_list_num_order.txt (Lee, Rosco, GamColor, Apollo). A lancer depuis la racine du depot : python scripts/gen_gel_correspondances.py
import html, shutil
SRC='whitecatbuild/build/white_cat_for_mingw/ressources/gel_list_num_order.txt'
brands=['Lee','Rosco','GamColor','Apollo']
# Rosco recalculees le 16/12/2026 (couleur : table ARRI Orbiter gel->xy sous 3200 K ; transmission : catalogue Rosco).
# Ces references-la n'ont pas de mesure : couleur du nuancier du site Rosco ou ancienne valeur -> marquees approchees.
ROSCO_APPROX={'90','94','95','121','122','123','124','125','126','127','128','129','130','131','150','151','152','3401','3405','3406','3761'}
data={b:[] for b in brands}
for line in open(SRC,encoding='latin-1'):
    f=line.split()   # comme le sscanf de WhiteCat : tout blanc separe (le fichier melange tabulations et espaces)
    if len(f)<6 or f[0] not in data: continue
    try: ref=int(f[1]); r,g,b=int(f[3]),int(f[4]),int(f[5])
    except ValueError: continue
    tr=f[6].strip() if len(f)>6 and f[6].strip() else ''
    data[f[0]].append((ref,f[2].replace('_',' '),r,g,b,tr))
B='<span class="wc-v010" style="display:inline-block;background:#2a7ab0;color:#fff;font-size:0.75em;font-weight:bold;padding:0 0.4em;border-radius:3px;vertical-align:middle;" title="Nouveau en version 0.10">0.10</span>'
def pct(v): return round(v*100/255)
def page(lang):
    fr=(lang=='fr')
    T=dict(
      title=('Correspondances des gélatines' if fr else 'Gel color matches'),
      toc=('Table des matières' if fr else 'Table of contents'),
      sw=('<a href="trichromie_correspondances_eng.html">🇬🇧 English</a>' if fr else '<a href="trichromie_correspondances.html">🇫🇷 Français</a>'),
      intro1=('Ces tableaux donnent, pour chaque gélatine, la couleur utilisée par la <a href="trichromie.html" class="wikilink1">fenêtre Color</a> : les niveaux de rouge, vert et bleu (en %), la transmission de la gélatine et l\'équivalent en trichromie soustractive cyan / magenta / jaune (C = 100 − R, M = 100 − V, Y = 100 − B).'
              if fr else
              'These tables give, for each gel, the color used by the <a href="trichromie_eng.html" class="wikilink1">Color window</a>: red, green and blue levels (in %), the gel transmission and the subtractive cyan / magenta / yellow equivalent (C = 100 − R, M = 100 − G, Y = 100 − B).'),
      intro2=('Ce sont des couleurs d\'écran, approchées : elles servent à retrouver une teinte, pas à reproduire exactement une gélatine sur scène. Les couleurs Rosco sont calculées à partir des mesures publiées par ARRI (gélatine éclairée en 3200 K) et des transmissions du catalogue Rosco ; les références marquées * n\'ont pas de mesure et sont approchées.'
              if fr else
              'These are approximate screen colors: they help find a hue, not reproduce a gel exactly on stage. Rosco colors are computed from the measurements published by ARRI (gel lit at 3200 K) and the transmissions of the Rosco catalogue; references marked * have no measurement and are approximate.'),
      cols=(['Réf.','Nom','R %','V %','B %','Transmission','C %','M %','Y %','Couleur'] if fr else ['Ref.','Name','R %','G %','B %','Transmission','C %','M %','Y %','Color']),
    )
    out=[]
    out.append('<!DOCTYPE html>\n<html lang="%s" dir="ltr">\n<head>\n  <meta charset="utf-8" />\n  <title>%s — WhiteCat</title>\n  <meta name="date" content="2026-12-15"/>\n  <link rel="stylesheet" type="text/css" href="lib/exe/whitecat.css"/>\n</head>\n<body>\n<div class="dokuwiki export">\n\n<div class="lang-switch">%s</div>\n' % ('fr' if fr else 'en', T['title'], T['sw']))
    out.append('<!-- TOC START -->\n<div id="dw__toc">\n<h3 class="toggle">%s</h3>\n<div>\n<ul class="toc">\n<li class="level1"><div class="li"><a href="#correspondances">%s</a></div>\n<ul class="toc">\n' % (T['toc'],T['title']))
    for b in brands:
        out.append('<li class="level2"><div class="li"><a href="#%s">%s</a></div></li>\n' % (b.lower(), b))
    out.append('</ul>\n</li>\n</ul>\n</div>\n</div>\n<!-- TOC END -->\n\n')
    out.append('<h1><a name="correspondances" id="correspondances">%s</a></h1>\n<p class="level1">\n%s\n</p>\n<p class="level1">\n%s\n</p>\n' % (T['title'],T['intro1'],T['intro2']))
    for b in brands:
        out.append('\n<h2><a name="%s" id="%s">%s</a> <span style="font-size:0.7em;font-weight:normal;">(%d)</span></h2>\n<div class="table"><table class="inline" style="width:100%%;">\n\t<tr class="row0">' % (b.lower(),b.lower(),b,len(data[b])))
        out.append(''.join('<th class="col%d">%s</th>'%(i,c) for i,c in enumerate(T['cols'])))
        out.append('</tr>\n')
        for n,(ref,name,r,g,bb,tr) in enumerate(data[b]):
            R,G,Bp=pct(r),pct(g),pct(bb)
            trs=(tr.replace('.',',')+' %' if fr else tr+' %') if tr else '—'
            sw='<span style="display:inline-block;width:2.2em;height:1em;vertical-align:middle;border:1px solid #888;background:rgb(%d,%d,%d);"></span>'%(r,g,bb)
            cells=[str(ref),html.escape(name)+(' *' if b=='Rosco' and str(ref) in ROSCO_APPROX else ''),R,G,Bp,trs,100-R,100-G,100-Bp,sw]
            out.append('\t<tr class="row%d">'%(n+1)+''.join('<td class="col%d">%s</td>'%(i,c) for i,c in enumerate(cells))+'</tr>\n')
        out.append('</table></div>\n')
    out.append('\n</div>\n</body>\n</html>\n')
    return ''.join(out)
for lang,fn in [('fr','trichromie_correspondances.html'),('en','trichromie_correspondances_eng.html')]:
    open('doc/'+fn,'w',encoding='utf-8',newline='\n').write(page(lang))
    shutil.copy('doc/'+fn,'whitecatbuild/build/white_cat_for_mingw/doc/'+fn)
print({b:len(v) for b,v in data.items()})
