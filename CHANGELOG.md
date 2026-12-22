# WhiteCat — Changelog

## Version 0.9.2 (en cours — Jacques Bouault)

### Channel Macros et fenêtre LIST — retours d'Olivier (décembre)

- **Fix : Follow + Play A.Pl relançait le son au début à chaque mouvement du circuit** (et ne le laissait jouer qu'une fois le circuit immobile). Play ne fait plus rien si le lecteur joue déjà.
- **Fix : Volume A.Pl en Follow Inv.** restait toujours au maximum ; **FaderLFOSpeed en Follow Inv.** renvoyait la valeur MIDI inversée sur le niveau du fader au lieu de sa vitesse LFO.
- **Macros : l'affichage suit immédiatement** les niveaux modifiés par une macro (Ch>FaderNum, Fader Level…), au lieu d'attendre jusqu'à une seconde.
- **Macros : Val 1 garde le nombre affiché quand on change de condition** et le convertit (seuil de 40 % ↔ circuit 40). Avant, 40 tapé avec un seuil devenait le circuit 103 en Follow.
- **Macros : la molette fait défiler Condition et Action** au survol, en mode edit (comme dans le Banger).
- **Liste : le numéro des circuits qui portent des macros est en vert** (vif : au moins une macro active ; pâle : définie mais coupée).
- **Liste : nom d'un circuit édité au double-clic** en mode edit (Entrée valide, Échap annule) ; l'ancienne méthode par la fenêtre NAME reste.
- **Fix : reset show** : le damper des faders (marche/arrêt et type) restait celui du spectacle précédent.
- **Doc : page LIST / Channel Macros refaite** (FR/EN), Ch>FaderNum et Ch>Stage expliqués, nouvelles captures.

### Paquets Linux / Raspberry Pi / Mac, saisie directe de l'IP — retours de Théo (décembre)

- **Paquets Linux, Raspberry Pi et Mac fabriqués automatiquement** (GitHub Actions, `.github/workflows/build.yml`, scripts `scripts/pack_linux.sh`, `pack_mac.sh`, `mac_deps.sh`). Linux compilé sur Ubuntu 22.04 : fonctionne sur Ubuntu 22.04+, Debian 12, Raspberry Pi OS Bookworm. Documentation incluse.
- **Fix Linux : les bibliothèques embarquées cherchaient leurs voisines dans le système** (RUNPATH de libpulse) → WhiteCat pouvait refuser de démarrer sur une autre distribution. Corrigé (patchelf `$ORIGIN`).
- **Fix : « Error opening file memories… » au premier lancement** des paquets Linux / Mac : la sauvegarde vierge `saves/last_save` manquait (`scripts/runtime/last_save.tar.gz`).
- **Mac : binaire universel (Apple Silicon et Intel), macOS 10.13 (High Sierra) ou plus récent** — une seule application pour tous les Mac depuis 2012 environ (selon leur version de macOS).
- **Mac** : application autonome `WhiteCat.app` en image disque `.dmg` (frameworks SDL2 officiels). Les fichiers livrés sont dans l'application ; le dossier de travail est `Documents/WhiteCat` (spectacles, réglages, jamais écrasés par une mise à jour). Corrige « Couldn't load Fonts/doom.ttf » quand macOS déplace une application non signée (App Translocation).
- **Mac : touches [+] et [-] reconnues** sur clavier Mac (AZERTY : le « = + » n'est pas à la même place que sur PC) → « 1 + 2 + 50 Entrée » fonctionne.
- **CFG > dmx : saisie directe de l'adresse IP Art-Net** (« To IP ») : double-clic, taper, Entrée. Une adresse invalide est refusée avec un message (« Invalid IP address ») et l'ancienne est gardée. L'ancienne méthode (taper puis cliquer la case) reste. Doc DMX : rappel de l'adresse de diffusion en Broadcast (x.x.x.255).
- **Saisie directe (tous les champs) : un clic en dehors du champ valide la saisie**, et les espaces de fin laissés par les anciennes saisies F5 ne sont plus édités (les premiers retours arrière les effaçaient sans effet visible).

### Wizard et Channel Views — retours d'Eric (décembre)

- **Fix : la vue « Patched » restait vide après un patch.** Elle excluait tout circuit déjà présent dans une autre Channel View : avec des vues couvrant tous les circuits, elle se vidait. Elle liste désormais **tous** les circuits patchés, comme l'indique la doc (même correctif qu'en 0.10).
- **Fix : Wizard CH Replace faisait apparaître des valeurs inconnues** (visibles dans une mémoire vide comme la 0). La redistribution lisait une case de travail jamais initialisée : valeur aléatoire dans le premier circuit de remplacement, et décalage d'un cran des suivants, dans toutes les mémoires de la plage.
- **Wizard : Reload from disk** revient désormais au dossier de WhiteCat après le rechargement (comme au démarrage), au lieu de rester dans le dossier du spectacle — piste probable d'une fermeture de WhiteCat signalée sous Windows, non reproduite.
- **Fix : Wizard CH « Select unused Channels ».** Le tableau des circuits utilisés n'était pas initialisé (sélection en partie aléatoire) et l'option *On ALL the memories* était ignorée.
- **Fix : Wizard CH et circuit 512.** Set / Add / Reduce s'arrêtaient au circuit 511, et le rechargement de la scène après le Wizard aussi.
- **Fix : listes de circuits du Wizard.** En descendant la liste, les dernières lignes lisaient au-delà du texte (caractères parasites) ; une petite sélection après une grande pouvait garder des restes de l'ancienne ; Clear remplissait les lignes d'espaces sans fin de chaîne, et le Clear de « Selected Channels » remettait à zéro la position de l'autre liste.

### CFG core, Echo, Help — retours d'Olivier (décembre)

- **Fix : réglages périmés réappliqués après un rechargement.** Au chargement (et au *Reload from disk* du Wizard), les sélections courantes — chaser, preset Echo, banger, défilement des tracks — sont désormais ramenées dans les limites de CFG > core. Un rechargement partiel pouvait réappliquer une ancienne sélection hors limites (ex. preset Echo n°10 avec un maximum de 10) — piste sérieuse de la fermeture signalée par Eric.
- **CFG > core : réduire un maximum ramène la sélection dans les limites** (ex. chaser 50 sélectionné, maximum passé à 20 → chaser 20) et affiche un avertissement : les éléments au-delà sont masqués, pas effacés, et reviennent si on remonte le maximum.
- **CFG > core : une valeur hors limites affiche un message** (« Value out of range », avec les bornes du paramètre) au lieu d'être ignorée sans rien dire. Vaut pour tous les paramètres.
- **Echo : seuls les presets actifs sont affichés et cliquables** (selon le maximum de CFG > core).
- **Minifaders : numéro centré** dans sa colonne.
- **Help : l'introduction indique « Béta 0.9.2 / Décembre 2026 »** (affichait encore 0.9.1).
- **CFG > core : libellé « Tracks/Chasers » → « Tracks/Chaser »** (nombre de tracks par chaser).
- **Doc minifaders : presets de sélection.** La doc affirmait que [F2] fonctionne avec les presets de sélection (faux : seuls [F1] Store et [F4] Clear s'y appliquent). Section réécrite en étapes (enregistrer / vider / rappeler), avec renvoi vers F1-F4 sur le dock actif d'un minifader.
- **Linux : `install.sh` exécutable dans git** (après un clone, il fallait faire `chmod +x`) ; plus d'avertissement `cp: … -n is non-portable` dans `setup_linux.sh` (`--update=none` quand le système le connaît).
- **README et « Le coin des développeurs » (FR/EN), section Linux** : `setup_linux.sh` + `make` + `./install.sh` (lancé depuis la racine du dépôt), clone dans n'importe quel dossier, archive de la release prête à l'emploi (à décompresser où l'on veut, sans la copier dans un clone), WSL, `-j2` sur Raspberry Pi 3. Retours d'Olivier.
- **Fix : contours de grands cercles discontinus** (ex. cercle extérieur de la roue Time, en 4 morceaux). Le tracé des contours s'arrêtait quand son tampon de points était plein, laissant un trou à chaque diagonale au-delà d'environ 90 px de rayon ; le tampon est maintenant vidé au fur et à mesure.
- **Time : le trait reliant la roue au rond MIDI out** dépassait à l'intérieur du rond ; il s'arrête sur son bord.
- **Time : la roue est un vrai cadran d'horloge** — 0 en haut, 15 à droite, 30 en bas, sur un tour complet. Les repères (0, 5… 55 ; 00, 10… 90 en centièmes) sont placés par calcul et régulièrement répartis au lieu d'être positionnés à la main, le curseur est centré sur son trajet, et la valeur est calculée d'après la direction de la souris. Les valeurs internes, les shows et l'affectation MIDI ne changent pas.
- **Fix : le chrono de la fenêtre Time paraissait faux** — les secondes ne se mettaient pas à jour chaque seconde et les centièmes ne défilaient pas. Le ticker intelligent ne détectait pas le chrono et laissait l'affichage au repos ; le comptage était juste. L'affichage reste actif tant que le chrono tourne.

### MIDI — Sortie (OUT)

- **Fix : sélection du périphérique MIDI OUT impossible** dès qu'un périphérique MIDI IN était présent. Dans la fenêtre de configuration MIDI, le clic posait son indicateur à `do_connect_out[j + compt_midi_in]` (et lisait l'état au même décalage), alors que l'ouverture du port lit `do_connect_out[j]`. Vestige de l'époque MidiShare (liste IN+OUT commune) ; RtMidi indexe IN et OUT séparément. Le décalage `+compt_midi_in` est retiré.
- **Fix : Control Change jamais émis en sortie**. `emit_midi_out()` envoie les faders avec le type MIDI `miditable[0]` (convention WhiteCat : `4` = Control Change), mais `midi_backend_send()` codait le CC en `case 3` sans `case 4` → les CC tombaient dans `default` et n'étaient jamais envoyés. CC géré à `case 4` (les Notes, types 1/2, fonctionnaient déjà).
- *Note : sous Windows, un port MIDI créé à chaud (ex. loopMIDI) après le lancement n'apparaît qu'au redémarrage — limite de l'API WinMM, pas un bug WhiteCat. Créer/brancher les ports avant de lancer WhiteCat.*

### Banger — Bouton LOOP

- **Fix : la mise en boucle ne fonctionnait pas**. L'intervalle de relance utilisait un facteur `×10000` hérité du timer Allegro : à 50 Hz, un réglage de « 2 s » donnait ~400 s avant relance. Corrigé en `×50` (`do_loop_bang()` tourne à 50 Hz → `time_loop_banger` est réellement en secondes).
- **Fix : affichage figé pendant une boucle**. Le « ticker intelligent » (cap fps d'économie CPU) détecte les LFO/chasers/GO/dampers mais pas les bangers : un banger en boucle laissait WhiteCat passer en veille d'affichage → les événements paraissaient désynchronisés/manquants **à l'écran** (la sortie DMX/MIDI restait correcte ; bouger la souris « réparait »). Les bangers en boucle sont ajoutés à la détection d'activité du rendu. Aucun surcoût au repos.

### Banger — paramètres écrasés au chargement du show

- **Fix : les paramètres des bangers Cues et Windows étaient tronqués à chaque chargement.** `sanitize_banger_params()`, appelée juste après la relecture de `banger_values`, bornait le paramètre principal des bangers de **type 6 (Cues)** à `core_user_define_nb_bangers` (128 par défaut) : un banger appelant la cue 250 revenait à 128. Bornes corrigées — partie entière 0-999 et partie décimale 0-9, cette dernière n'étant jusque-là pas bornée du tout. Même erreur pour le **type 3 (Windows)**, dont le paramètre dépend de l'action (numéro de banger pour l'action 4, groupe de faders max 48 pour l'action 2) et qui était borné au nombre de bangers dans tous les cas.
- **Fix : le 128e banger ne se déclenchait jamais.** `do_bang()` testait `banger_is<127` au lieu de `<128`.

### Faders — Lock

- **Fix : un clic sur Lock mettait le fader à zéro.** Le toggle Lock était inversé/incomplet et `locklevel` valait 0 par défaut : sans master lock actif, le déverrouillage restaurait `niveau_sauvé × locklevel = 0`. Toggle corrigé et `locklevel` par défaut = plein (255).

### Faders — Flash

- **Fix : le fader ne redescendait pas immédiatement à l'écran au relâchement du Flash** (il restait figé haut jusqu'à un mouvement de souris). Le relâchement est détecté dans le code de dessin, mais le niveau n'est restauré qu'au tick suivant du merger : le rendu est désormais maintenu quelques frames après la fin du flash. Même classe de bug que le « banger en boucle ».
- **Fix : le Flash était lissé par le damper.** Un fader avec damper actif montait/redescendait progressivement au flash au lieu d'être instantané. Le flash écrit maintenant le niveau directement (et raccorde l'état du damper) → montée et descente instantanées.

### Faders — Damper

- **Fix : avec un damper actif, le fader ne redescendait pas complètement** (ex. piloté par LFO : il restait un poil au-dessus de 0). La glisse exponentielle du damper est asymptotique → elle n'atteint jamais la cible pile. Ajout d'un accrochage exact à la cible (snap) quand l'écart devient négligeable. Corrige aussi une initialisation manquante (`_damper_blocking_mode`/`_damper_accel`) qui pouvait figer le damper.

### Faders — crash à l'ouverture (Linux)

- **Fix : ouvrir la fenêtre Faders (F10 ou clic) faisait quitter WhiteCat instantanément** avec certains shows (signalé par un beta sous Linux). Cause : `string_docktypfx` était un `char[8]` alors que le rendu y écrit l'étiquette de type de dock — `"Grid P.%d"` fait déjà **9 octets** avec le `\0` (« Grid P.1 » = 8 caractères), donc **débordement de tampon systématique** dès qu'un dock est de type Grid, Draw ou Echo (et bien pire avec un index résiduel : « Grid P.1000 » = 12 octets). Buffer porté à 16. Bénin sous Windows, **fatal sous Linux** (le débordement d'un buffer global y tombe sur une zone non mappée) — d'où le fait qu'il ne se reproduisait pas côté Windows. *(Les minifaders n'étaient pas touchés : ils ne dessinent pas ces étiquettes.)*
- **Durcissement de la même zone** : gardes de bornes ajoutées sur les index de dock avant tout accès tableau — la sentinelle « non assigné » (`ChaserAffectedToDck` = 999 par défaut) était utilisée telle quelle comme index. Bornage chaser `[0,128[`, gridplayer `[0,4[`, players audio `[0,4[` (rendu du fader, copies de nom `chaser_name`/`grider_name`, boutons play/loop audio embarqués). Et `detect_dock_used()` ne renvoie plus une variable non initialisée quand aucun dock sélectionné n'est atteint (fallback dock 0).

### LFO / chasers — saccade au démarrage d'une animation (Linux)

- **Fix : la progression d'un fader (saw/LFO) et le clic sur Loop étaient saccadés au début du mouvement**, y compris sur une tranche non concernée (signalé par un beta sous Linux ; « moindre avec plusieurs cœurs »). L'automation (LFO, chasers, crossfade) tourne sur le thread du ticker ; le rendu dort dans `SDL_WaitEventTimeout` sur le thread principal. `wc_request_refresh()` posait un drapeau mais ne **réveillait** pas le thread principal → la première frame pouvait être retardée jusqu'à ~1 s en mode idle. `wc_request_refresh()` pousse désormais un `SDL_USEREVENT` throttlé (~26/s, aligné sur le cap 25 fps) qui réveille immédiatement la boucle de rendu. La sortie DMX était déjà correcte (bug purement à l'écran).

### Robustesse — chemins et chargement

- **`chdir` vers le dossier de l'exécutable à la sortie** : garantit que les assets (`Fonts/`, `gfx/`, `user/`) restent trouvés à côté de l'exe (utile sous Linux / lancement depuis un autre répertoire de travail).
- **Fix : lecture sur un `FILE*` invalide dans `load_show_coming_from()`** — une accolade mal placée faisait exécuter `fgets`/`fclose` **hors** de la branche « fichier ouvert avec succès » quand `show_coming_from.txt` était absent. Bloc correctement refermé.

### Séquentiel — temps (affichage + saisie)

- **Fix : temps affichés en retard.** En enregistrant un temps (Up/Down/délai) de cue, l'écran gardait l'ancienne valeur jusqu'à un mouvement de souris (rendu en cap idle). `affect_time_entry_to_mem` recalcule maintenant les chaînes (`do_sprintf_job`) et **force le rafraîchissement** (`wc_request_refresh`) ; idem après les paires délai/temps de la touche « L » (écrites après coup). Même classe de bug que echo/faders/grid players.
- **Fix : saisie de temps > 59 s.** Taper « 80 » donne désormais **1 min 20 s** (report des secondes ≥ 60 sur les minutes) au lieu d'être clampé à 59 s. Plafond 59:59.
- **Nettoyage** : suppression du flag mort `someone_changed_in_sequences` (écrit ~20 fois, jamais lu — vestige iCat).

### Séquentiel — bouclage stage/preset +/-

- **Fix : les boutons stage/preset +/- sautaient les mémoires limites 0.0 et 999.9 au bouclage** (signalé par un beta). En montant, la 999.9 n'était jamais atteinte ; en descendant, la 0.0 — la garde de bouclage renvoyait à l'autre bout **avant** de tester la valeur limite. Remplacé par un parcours modulo (chaque numéro visité une fois, bornes comprises). Corrige au passage un **gel possible** (boucle infinie) de la liste des cues à venir et du double-GO quand le show contient moins de cues que de lignes affichables (garde sans drapeau `turn`).

### Espace circuits — Vue Classical

- **Fix : le premier circuit d'une page (1-12, 49-60, …) caché sous la barre « Ch.View ».** L'auto-scroll à la sélection (`set_channel_scroll`) plaçait la 1re rangée de chaque page de 48 trop haut (Y=36, sous le clip à ~53). Offset -3 appliqué à tous les paliers (= valeur déjà validée au démarrage).

### Channel Views — numéro dans les popups

- **Fix : numéro de vue décalé de +1 dans les popups de confirmation.** Enregistrer/modifier la Channel View 14 affichait « RECORD Channel View 15 ? ». Les popups (RECORD/MODIFY/CLEAR/REPORT/Build…) ajoutaient `+1` au numéro alors que le carré de la vue et l'index interne utilisent déjà le même numéro (1-15) — vestige de la refonte des Channel Views (ex-index 0-based). `+1` retiré.

### Echo — Affichage

- **Fix : animation de l'echo saccadée à l'écran** (fluide seulement en bougeant la souris). Le « ticker intelligent » ne détectait pas les echos en cours de rebond : ajoutés à la détection d'activité du rendu (même correctif que les bangers en boucle). La sortie DMX, elle, était correcte.

### Sauvegarde / Chargement — Rapport

- **Fix : ligne « audio_conf.txt readed » affichée en rouge** au rechargement d'un show alors que la lecture réussissait. Plusieurs opérations partagent le même slot de rapport (`idf`) ; la branche succès ne remettait pas l'indicateur d'erreur à zéro. Corrigé.

### Grid players

- **Fix : plantage (thread ticker) en éditant / navigant dans une grille.** Dans `gridder_prepare_cross()` (calcul du fondu, appelé 50×/s par le ticker), les indices `grid_in_preset` (grille/pas du pas *suivant*) pouvaient sortir des bornes selon le chemin (goto, asservissement séquentiel, ou `pas+1 = 1024` au dernier pas) et l'accès `grid_times[grille][pas]` lisait **hors du tableau** → access violation (`0xC0000005`), diagnostiquée via `wc_debug.txt` (adresse → `grider_calcul.cpp:334`). Indices désormais **bornés** (grille 0-127, pas 0-1023) avant tout accès ; la 1re occurrence est loguée pour tracer la cause. *(Un garde-fou d'affichage a aussi été ajouté à l'aperçu « pas précédent » qui lisait le pas -1 au pas 1 — bénin sur tableau contigu, mais incorrect.)*
- **Fix : animation saccadée à l'écran** (fluide seulement en bougeant la souris). Le « ticker intelligent » ne détectait pas les grid players en lecture : ajoutés à la détection d'activité du rendu (même correctif que les bangers en boucle / l'echo). La sortie DMX, elle, était correcte.
- **En-tête réagencé** : le titre « Grid Players » (écrit sur deux lignes, qui débordait) passe sur **une seule ligne** ; les champs Beg.Chan / Col / Rows / edit / View / cases GridPlayers sont décalés à droite pour lui faire de la place (rendu **et** zones de clic alignés).
- **Global viewer** : la ligne Grid / Step est recadrée de quelques pixels vers la droite (le label « Grid » touchait le bord gauche de la fenêtre).

### Bangers — vestige iCat retiré

- **La catégorie « iCat »** (et son action « iCAT Builder » dans la catégorie Windows) subsistait dans le sélecteur d'événements banger alors que la fenêtre iCat a été supprimée. Catégorie rendue inatteignable (défilement vers le haut ET vers le bas + chargement d'un show) et code mort retiré.

### Interface

- **Navigateur import/export corrigé** : le contenu des sous-dossiers (`ascii`, `pdf`…) ne s'affichait pas — le chemin de scan pointait sur le dossier lui-même au lieu d'y descendre. Corrigé (Windows + Linux/macOS). L'entrée « remonter d'un dossier » est désormais une **petite flèche retour** (au lieu du `..` peu lisible), synthétisée à l'identique sur toutes les plateformes ; l'entrée système `.` est masquée. Choisir un élément dans la liste annule proprement une saisie de nom en cours.
- **Noms éditables au double-clic** (nom de show — Save *Binary* et *Import/Export* —, nom de **banger**, nom de **grid player**, nom de **chaser** et de ses **pistes**) : double-cliquer sur un champ de nom permet de le saisir **directement**, sans passer par la fenêtre texte F5 (curseur blanc, flèches, backspace, UTF-8) ; Entrée valide, Échap annule, un clic sur le bouton d'action valide aussi le nom en cours (et re-détecte le format à l'import). Repose sur un **composant d'édition inline réutilisable** (`wc_inline_edit`). Le nom des pistes de chaser était même **introuvable** avant (F5 + clic sur le bouton ON en mode edit) — désormais découvrable par double-clic direct. Cohérence visuelle : les boîtes de nom (banger, grid, chaser) passent au **bleu** standard ; les repères de ligne de la grille des bangers passent en **blanc**.
- **Fenêtre principale redimensionnable à la souris** : on peut désormais agrandir / rétrécir la fenêtre en tirant ses bords. L'interface garde ses coordonnées fixes — agrandir donne plus d'espace vide autour, rétrécir rogne le bas / la droite. *(Sous Windows, le contenu peut apparaître étiré pendant le glissement de bordure — boucle de redimensionnement modale de l'OS — puis redevient net au relâché ; sous Linux/X11 c'est en principe plus fluide.)*
- **Fix : nom (F5) — chiffres du pavé numérique comptés double** (« 01 » donnait « 0101 »). Les touches du pavé numérique portent le bit `SDLK_SCANCODE_MASK` : elles échappaient au filtre qui laisse la saisie texte à `SDL_TEXTINPUT` en mode nom → elles étaient ajoutées deux fois (file de touches + `SDL_TEXTINPUT`). Traitées comme les chiffres de la rangée du haut.
- **Boutons du menu haut allumés fixes** (Blind, HiPass, MidiAffect, MidiMute) : leur état actif clignotait via l'alpha du « blinker », qui n'avance qu'au réveil du rendu (souris) → le clignotement se figeait souris immobile et « repartait » au moindre mouvement (signalé « parasité par la souris » par un beta). Passés en **allumé fixe**. MidiAffect état 1 remplissait avec une couleur **noire dans certains thèmes** (invisible) → passé en **bleu vif**, distinct du voisin.
- **Fix : bouton Help inactif sous Linux.** Il lançait `start file://…doc/introduction.html` — `start` est une commande **interne à cmd.exe** (inexistante sous Linux), et le chemin était en plus **mal formé** (séparateur manquant). Remplacé par un helper portable `wc_open_path()` (`start` Windows / `xdg-open` Linux / `open` macOS), chemin joint par le séparateur de la plateforme.
- **Help : repli sur la doc en ligne si `doc/` est absent** (paquet Linux sans le dossier `doc/` à côté de l'exe) → ouverture de la version en ligne (`arpschuino.github.io`) au lieu de ne rien faire. Le bouton reste allumé ~1,2 s puis se réinitialise (retour visuel que le clic a été pris).
- **Fix : zone de clic du numéro d'univers Art-Net décalée** (CFG > network, champ « univers à écouter », à côté de *Affect to dock*). La zone cliquable était en `y[+25,+47]` alors que la case est dessinée en `y[+12,+37]` → il fallait cliquer dans le bas de la case ou juste en dessous. Zone alignée sur la case.
- **Fix : les choix « do calculation » (CFG core) n'étaient pas retrouvés à l'ouverture.** Ces interrupteurs (familles de calcul actives : LFO, crossfade, chasers, grids, echo…) sont une préférence globale sauvée dans `config_core.txt` (au clic *SaveCFG*) et rechargée au démarrage — mais `GlobInit()` les remettait tous à *on*, et `GlobInit` est appelé par `Load_Show()` qui tourne **après** le rechargement → les choix étaient écrasés (les compteurs nb_faders/nb_docks, eux, survivaient car `GlobInit` n'y touche pas). Corrigé comme les compteurs : défaut à *on* à froid + `GlobInit` ne les réinitialise plus. Sauvegarde inchangée (uniquement au clic *SaveCFG*). Signalé par un beta.

### Interopérabilité — import ASCII (ETC Eos / Cobalt / Congo)

Portage sur 0.9.2 de l'import ASCII amélioré (hors 16 bit, réservé à 0.10). L'import lit désormais les fichiers USITT ASCII d'**Eos, Cobalt et Congo** en plus du format WhiteCat.

- **Mots-clés insensibles à la casse.** Eos écrit en TitleCase (`Cue`, `Text`, `Up`, `Down`, `Chan`, `Patch 1`, `Clear All`, `Sub`) ; WhiteCat/Cobalt en majuscules. Tout est lu indifféremment. Les lignes de cue **indentées** d'Eos sont gérées (blanc de tête retiré).
- **Patch remis à plat à l'import.** `Clear All` / `CLEAR PATCH` vide **tout** le patch avant de le remplir (auparavant seuls les circuits *sélectionnés* — donc rien à l'import) : plus de patch droit fantôme sous les circuits non listés.
- **Noms de mémoires et de submasters propres.** Copie à **longueur exacte** (plus de petit rectangle en fin de label, c'était le `\n`), **accents corrects** (texte Latin-1 d'Eos converti en UTF-8, UTF-8 déjà présent laissé tel quel), et plus de **nom fantôme** : `flagcue`/`flagsub` coupés en fin de bloc (ligne vide) → un `Text` d'effet/palette ne fuit plus sur la dernière mémoire.
- **Masters / submasters importés.** Masters Congo (`$MASTPAGEITEM` + `CHAN`) et submasters Eos (`Sub` + `Text`/`Chan`) versés dans les docks de faders (page/n° → dock, item/n° → fader), niveaux `@H` (Eos) comme `/H` (WhiteCat).
- **Niveaux 16 bit d'Eos** (`$$ChanMove`, notation `@Hxxxx`) lus en prenant l'**octet de poids fort** (0.9.2 = moteur 8 bit). *(Le vrai 16 bit — dimmers `Dimmer_16B`, devices — reste réservé à la 0.10.)*

### Plan de feux (Light plot) — rotations, shapes et nouveaux symboles

- **Fix : rotation des symboles inopérante.** Depuis la migration SDL2, `Poly::RotateBy()` accumulait bien l'angle mais `Poly::Draw()`/`Fill()` dessinaient les sommets bruts sans jamais l'appliquer. Comme `Poly` est le corps de **tous** les symboles de projecteurs (carcasse, poignée, ponts…), la rotation ne se voyait plus. La rotation est maintenant réellement appliquée autour du pivot.
- **Fix : rotation des shapes.** Même cause pour les shapes **rectangle** et **polygone** (`Poly`) → corrigées par le même correctif.
- **`Circle::DrawSlice` réimplémenté** (part de tarte pleine + contour, avec rotation). Depuis SDL2, `DrawSlice` dessinait un cercle plein en ignorant les angles et `Circle::RotateBy` était un no-op. Convention rétablie : `DrawSlice(couleur, angle_départ, amplitude)`. Corrige la shape **cône/slice** (ouverture + rotation) **et** les **lentilles** de tous les symboles (demi-disque orienté indiquant le projecteur). Remplissage **scanline** sans trous.
- **Fix : shape « curtain ».** Les demi-cercles alternés (dessus/dessous de la ligne) s'affichent enfin correctement et **restent alignés sur la ligne quel que soit l'angle** du shape (conversion d'angle écran → repère de `DrawSlice`).
- **5 nouveaux symboles** : **Moving Head Wash / Beam / Spot** (silhouette de lyre commune : embase + bras + tête + lentille, tête différenciée), **LED Par** (corps cylindrique en perspective + face à 7 LEDs, orientable) et **Scanner** (corps avec encoche + miroir diagonal). Types 67 → 71. *Migration* : les shows enregistrés avant l'ajout rechargeaient une taille nulle pour ces symboles (tableau `size_symbol` sérialisé) → désinfection au chargement (taille/nom par défaut rétablis).
- **Fix : « 999 » à la sélection.** Un clic près de l'origine du plan pouvait « sélectionner » un emplacement de symbole vide (type 999), affiché dans la fenêtre des symboles. Les emplacements vides ne sont plus sélectionnables (évite aussi une lecture hors-limites de `symbol_nickname`).

### Thème — garde-fou lisibilité

- **Fix : thème « Couleurs au choix » illisible (écran tout noir).** Choisir un fond et un texte de teintes trop proches (ex. les deux noirs) rendait l'interface illisible, sans moyen de revenir en arrière. Le chargement du thème *user* force désormais une couleur de texte lisible (`CouleurLigne`, et `CouleurSelection`) quand son contraste avec le fond est insuffisant (blanc sur fond sombre, noir sur fond clair). S'applique à l'écran de config, au démarrage et au chargement de show.

### Audio — Pitch (OGG / FLAC)

- **Fix : le pitch était sans effet sur les fichiers OGG et FLAC.** `setPitchShift()` recrée le `SDL_AudioStream` avec une fréquence source multipliée par le ratio (effet bande magnétique), mais les cas OGG (`stb_vorbis`) et FLAC (`dr_flac`) étaient absents de ce branchement — seuls WAV, MP3 et chunk étaient traités. Le pitch était bien mémorisé mais le converter gardait la fréquence d'origine → lecture à vitesse et tonalité fixes quelle que soit la valeur du slider. Signalé par un beta (Linux et Windows).
- **Fix : le pitch était ignoré s'il était réglé avant de lancer le morceau.** `steal_locked()` (appelé à chaque chargement de fichier) ne réinitialisait pas `s.pitch`. Lors du chargement suivant, `setPitchShift()` voyait `old_pitch == ratio` et retournait immédiatement sans recréer le converter — le nouveau fichier démarrait donc toujours à pitch 1,0 même si le slider avait été bougé. `steal_locked` remet maintenant `pitch = 1.0f`, garantissant que `setPitchShift` reconstruira le converter au prochain appel.

### Audio — Boutons `>>` / `<<` (avance / retour rapide)

- **Fix : des appuis répétés sur `>>` ou `<<` arrêtaient la lecture (OGG / FLAC).** La garde `position + 100 000 < length_of_file_in_player` pouvait laisser passer un seek vers une position dépassant le nombre réel de samples : `length_of_file_in_player` est calculé depuis `length_ms × hz / 1000`, mais `length_ms` provient d'une division entière `total_samp × 1000 / hz` arrondie vers le bas — la reconversion en samples donnait une valeur légèrement *supérieure* au total réel. `stb_vorbis_seek` / `drflac_seek_to_pcm_frame` était alors appelé hors limites, mettant le décodeur en état d'EOF ; le remplissage suivant du `SDL_AudioStream` renvoyait 0 sample → `s.playing = false`. `setPosition` borne désormais le seek à `[0, total_samp − 1]` (OGG) / `[0, totalPCMFrameCount − 1]` (FLAC) et vérifie le code de retour de `stb_vorbis_seek` avant de mettre à jour l'état de lecture. Signalé par un beta (Linux, fichiers OGG et FLAC).
- **Fix : player 3 reculait dix fois trop loin** avec `<<`. Le seek du player 3 utilisait `position − 1 000 000` (7 zéros) au lieu de `position − 100 000` (6 zéros) — typo d'une lettre.
- **Fix : FLAC — fausse fin de fichier après un seek.** Après certains seeks, `dr_flac` pouvait renvoyer 0 frame loin de la fin réelle du morceau → lecture arrêtée. Si l'EOF survient à plus de 5 s de la durée déclarée, le décodeur est rouvert depuis le fichier en RAM et repositionné (le vrai EOF, lui, boucle ou arrête normalement). Un seek direct annule aussi un éventuel retour de boucle différé qui pouvait l'écraser.
- **Fix : un changement de dock relançait un player déjà en lecture.** Sur un fader piloté par un chaser, passer d'un dock à l'autre rappelait `play` sur le player audio même s'il jouait déjà. La relance n'a plus lieu que si le player est à l'arrêt.

### Démarrage — Bang Banger à l'ouverture

- **Nouveau : déclencher un banger au démarrage.** Réglage *CFG menu → main → Bang Banger* : taper le numéro du banger puis cliquer la case (0 = désactivé). Le banger est lancé à l'ouverture de WhiteCat, une fois le show chargé. Sauvegardé dans `user/config_onstart.txt` (4ᵉ valeur, à côté de camera / arduino / expert mode).
- **Windows : plus de popup système** (« L'instruction à … ») sur un PC dépourvu de certains matériels (carte son, FTDI…) : `SetErrorMode` au lancement ; les erreurs restent gérées par WhiteCat.

### Plan de feux (Light plot) — angles en degrés

- **Angles saisis et affichés en degrés** (0-360°) pour la rotation des symboles et des shapes, et pour l'**ouverture** des cônes/slices (nouvelle zone de saisie clavier). Auparavant valeur brute 0-1.
- **Fix : rotation sur un tour exact.** Le facteur de conversion était `6.5` au lieu de 2π (`6.283185`) → une rotation « pleine » dépassait le tour. Sens de rotation carcasse/lentille harmonisé.
- **Fix : boutons de direction (boussole)** : N/NE/E/SE/S/SW/W/NW donnent maintenant exactement 0/315/270/225/180/135/90/45° (valeurs approximatives auparavant).
- **Fix : curseur de choix de symbole** calé sur les 72 types réels (0-71) au lieu de 0-126.
- Tracé des polygones arrondi au pixel le plus proche (au lieu d'une troncature) → contours plus nets après rotation.

### Séquentiel — GO / PAUSE channels

- **Les circuits GO et PAUSE sont toujours repérés** dans l'espace circuits (vue Classical et vues) : contour vert / jaune au repos, clignotement plein pendant le GO / la pause (auparavant visibles uniquement pendant l'action).
- **Fix : cohérence affichage / sortie** : hors GO en cours, ces circuits sont forcés à 0 dans la saisie et les faders, pour ne pas envoyer de niveau parasite sur le canal de déclenchement.

### Mémoires — suppression et Wizard

- **Delete Mem sur une mémoire inexistante** : la confirmation affiche « Mem x.x does not exist » au lieu de proposer une suppression vide.
- **Touche Suppr** : après une saisie numérique (numéro de mémoire tapé), Suppr lance directement la suppression de cette mémoire, sans Shift.
- **Wizard — restaurer les mémoires supprimées** : la confirmation indique le nombre de mémoires restaurables dans la plage (« Restore N deleted Mem ») ou « No deleted Mem in range ».

### Clavier — mapping des touches (CFG)

- **Fix : le keyboard mapping ne fonctionnait plus** (signalé par un beta). Le mapping compare le code ASCII de la touche aux valeurs réglées ; depuis la migration SDL2, cet ASCII valait 0 pour Échap, Entrée, Tab, Backspace, Suppr et **tout le pavé numérique** → ces touches étaient impossibles à mapper. Valeurs Allegro rétablies : Échap = 27, Entrée = 13, Backspace = 8, Tab = 9, Suppr = 127, pavé `/` = 47, `*` = 42, `-` = 45, `+` = 43, chiffres `0`-`9` et `.` (verr. num. actif). Les valeurs de mapping des shows 0.8 redeviennent valides. *Conseil : `/` et `*` du pavé n'ont aucun raccourci WhiteCat — idéaux pour le mapping (le mapping s'ajoute au raccourci existant, il ne le remplace pas).*
- **Mapping inactif pendant une saisie de texte** (nom F5, nom à confirmer) : taper `/` ou `*` au pavé dans un nom ne déclenche plus la fonction mappée.
- L'affichage de la zone Keyboard Mapping n'indique plus « Allg » (scancode Allegro, purement informatif et devenu trompeur depuis SDL2) : `Asc= 27 KEY= ESC`.
- **Mapping par défaut** (nouveaux shows) : **THRU = `*`** (42) et **CLEAR = `/`** (47) du pavé numérique — deux touches sans raccourci WhiteCat, très pratiques. Les shows existants gardent leur mapping enregistré.

### Fenêtre Npad — CHECK − / CHECK +

- **Fix : après un CHECK depuis la fenêtre Npad, WhiteCat restait « bloqué en Ctrl »** (signalé par un beta). Les boutons CHECK ± simulaient Ctrl+flèche en allumant le **Ctrl virtuel** sans jamais l'éteindre : ensuite, impossible de donner des niveaux aux circuits, la barre d'espace enchaînait GO mémoire précédente / GO back / pause, et Shift+− / Ctrl+− ne donnaient plus que stage ±, jamais preset ±. CHECK ± effectue maintenant le check de circuit directement, sans toucher au Ctrl / Shift virtuels. Même correctif pour les commandes MIDI / TouchOSC CHECK ± (1825 / 1826).

### Séquentiel — saisie des temps au clavier

- **Fix : « 1.. » (une minute) donnait 1 min 1 s** (signalé par un beta). Après les minutes, rien ne restait à lire pour les secondes et WhiteCat lisait un tableau non initialisé (souvent un reste de la saisie précédente). Même défaut pour les centièmes quand on ne tapait que des secondes. Secondes et centièmes partent désormais de zéro ; une saisie mal formée (« 1.2.3 ») ne déborde plus.

### Sauvegarde / Chargement — réglages perdus à chaque ouverture

- **Fix : « Text AutoClose » se décochait à chaque redémarrage** (signalé par un beta) — et six autres réglages avec lui : MIDI *auto demute*, MIDI *mute on LFO*, affichage du *grid player dans le séquentiel*, *auto mute cuelist speed*, MIDI *Force Go* et la page *core* de la config. Lors du retrait du code iCat (0.9.x), leur relecture avait été supprimée par erreur : ils étaient toujours **enregistrés** dans le show mais plus **relus**. Relecture rétablie ; les shows sauvés en 0.9 retrouvent leurs réglages à la prochaine ouverture.

### Plein écran — touche Windows

- **Fix : en mode Fullscreen, la touche Windows semblait inopérante** (signalé par un beta, Windows 11). SDL2 plaçait la fenêtre plein écran « toujours au premier plan » : le menu Démarrer et la barre des tâches s'ouvraient **derrière** WhiteCat. La fenêtre n'est plus forcée au premier plan, et WhiteCat ne se réduit plus en perdant le focus (il reste affiché derrière l'application active). Aucun changement sous Windows 10.

### Channel macros — Fader Level

- **Fix : le macro « Fader Level » laissait le fader WhiteCat à 0 quand son damper était actif** (signalé par un beta : le fader motorisé bougeait via le MIDI out, mais pas le fader à l'écran). Le macro écrivait le niveau directement, sans passer par le damper, qui l'écrasait aussitôt par sa propre valeur. Le macro passe désormais par la même fonction que la souris : avec damper, le niveau devient la cible du damper (glisse lissée) ; sans damper, rien ne change.

### Faders — calcul désactivé (CFG > core > Do Calculations)

- **Plus de fenêtres Faders « leurres ».** Quand « Faders » est coupé dans *CFG > core > Do Calculations*, les faders ne calculent plus rien (ni LFO, ni sortie DMX) : les boutons LFO s'allumaient mais rien ne bougeait, sans aucune explication. Désormais les fenêtres **Faders** et **Minifaders** ne s'ouvrent plus dans ce mode (F10, menu, bangers, MIDI) : un **popup** indique où réactiver le calcul. Couper « Faders » ferme aussi ces fenêtres si elles sont ouvertes.

### Patch — courbes

- **Fix : à FF, les circuits pouvaient s'éteindre alors que le point 5 de la courbe était en haut** (signalé par un beta). À chaque déplacement d'un point, le calcul ajoutait des segments parasites au-delà du point 5 (nœuds « fantômes », voire données périmées hors tableau), qui retombaient tous sur la case de FF : sa valeur dépendait de ces restes. Seuls les 4 vrais segments sont désormais calculés, et **du point 5 jusqu'à FF la sortie vaut la valeur du point 5** (aussi au chargement). L'aperçu vert inclut maintenant FF. Corrige au passage une lecture hors tableau et des segments de taille nulle ou négative (points confondus ou croisés).
- **Édition des points plus fiable** : un point saisi reste accroché à la souris tant que le bouton est enfoncé (il décrochait lors des mouvements rapides) ; il reste dans le cadre et ne peut plus croiser ses voisins ; deux points collés sur la même verticale restent saisissables (c'est le plus proche de la souris qui réagit).

### Séquentiel — bouton Update

- **Nouveau : bouton « Update »** dans le séquentiel, juste après « Create » : ré-enregistre la mémoire (équivalent de **Ctrl+F1**), avec confirmation. **Affectable en MIDI** comme les autres boutons (« Update Mem », aussi dans l'export PDF des affectations). Suggéré par un beta.
- Rangée de boutons resserrée et décalée à gauche pour tenir dans la fenêtre ; la valeur de l'accéléromètre (vitesse de crossfade), qui était masquée, s'affiche désormais sous l'accéléromètre.

### Circuits — accélération de la molette

- **Nouveau : accélération de la molette réglable** (*CFG > main > Wheel acceleration* : Off / Low / Normal / High). En **Off**, un cran de molette = un pas (« Default step level »), sans accélération — pratique pour un réglage fin façon « roue » de console. **Normal** reproduit le comportement précédent (valeur par défaut). Réglage conservé dans `user/general_set_up.txt`. Suggéré par un beta.

### Grid player 1 intégré au séquentiel — case pas à « -1 »

- **Fix : la case « pas » du grid player 1 affichait parfois « -1 »** (signalé par un beta). Au GO sur une mémoire sans pas de grid player, la destination du grid player était calculée à -2 ; si un fondu du grid player était en cours, il se terminait sur ce pas inexistant. La destination n'est plus modifiée par une mémoire sans pas ; une coquille (mémoire en scène lue au lieu de la mémoire en preset) est corrigée, et le pas ne peut plus devenir négatif.

### Bangers — édition (retours d'un beta)

- **Fix : « Set Channel /100 Set At 0 » mettait le circuit à 1/255 au lieu de 0.** La conversion % → DMX ajoute 1 pour que le % s'affiche juste (50 % → 128 → « 50 »), mais l'ajoutait aussi à 0. Corrigé pour Set At, Set + et Set − (scène et blind) et pour l'End Pos d'un fader par banger. Même défaut corrigé hors bangers : saisie de l'End Pos d'un fader (clavier, fader, MIDI) et *CFG > main* (Check channel level, Dimmer check level).
- **Fix : « txt autoclose » ignoré** au nommage du texte d'une alarme : la fenêtre de texte restait ouverte. Même oubli corrigé pour le nom d'une Channel View, la description/annotation d'une mémoire (séquentiel) et l'adresse IP Art-Net.
- **Nouveau : saisie directe du texte d'une alarme** : [EDIT] enclenché, double-clic sur la case Action de l'évènement Alarm (Entrée valide, Échap annule), comme pour le nom du banger. L'ancienne méthode (F5 + clic) reste disponible.
- **Fix : après avoir décoché [EDIT], un cran de molette modifiait encore** le type ou l'action d'un évènement (la case survolée restait « armée »). La molette n'édite plus les bangers qu'en mode édition. Au passage, la molette vers le bas sur une Action pouvait la faire passer en négatif (mauvais index testé).
- **Nouveau : Freeze dans les bangers** (suggéré par un beta : geler la machine à fumée dans les mémoires où elle ne joue pas, lâchers…). Catégorie SetChannel, action **Freeze** : val1 = circuit, val2 = 1 gèle le circuit à son niveau de sortie du moment (comme le bouton Freeze), 0 le dégèle. Le Go Back fait l'inverse. Le bouton Freeze et les bangers partagent la même fonction (`set_channel_freeze`).
- **Molette sur Type / Action d'un évènement** : chaque cran redessine la fenêtre (la case survolée se ré-arme ; sans ça la molette semblait bloquée depuis qu'elle ne fait plus varier les circuits), et sous la première action on revient à la dernière (comme le clic boucle de la dernière à la première).
- **Fix : la molette faisait varier les circuits sélectionnés** pendant qu'elle servait à une fenêtre : édition d'un banger, listes du lecteur audio, listes de fichiers Save/Load, liste « Change Reaction » de la config MIDI. Elle ne pilote plus les circuits quand une fenêtre l'utilise.

### Channel Views — nommage

- **Nouveau : saisie directe du nom d'une Channel View** par double-clic sur son titre (Entrée valide, Échap annule). L'ancienne méthode (F5 + clic) reste disponible. Le nom est désormais borné à 25 caractères (un nom plus long débordait, un `%` dans le nom était interprété).

### Channel Views — Build View depuis mémoires / faders (M, F, ALL)

- **Fix : mauvaise mémoire** : le numéro tapé était converti sans arrondi (« 2.3 » construisait depuis la mémoire 2.2). Sans numéro tapé, la vue était vidée et renommée « Mem 0.0 » : un message « Type a memory number first ! » s'affiche désormais.
- **Fix : les constructions « ALL » (mémoires, faders, les deux) donnaient des listes fausses** (circuits perdus, doublons, circuits fantômes) : la remise en ordre de la liste lisait un tableau non initialisé et ne parcourait les numéros de circuit que jusqu'au *nombre* de circuits de la vue. Réécrite (liste triée, sans doublon). « ALL faders » ajoutait un circuit autant de fois que de docks le contenant (débordement possible du tableau de la vue). Le circuit 512 était ignoré.
- La vue construite est **activée** (comme après Store / Modify). Report (F3), qui utilise la même remise en ordre, ne laisse plus de trous dans les autres vues.

### Circuits gelés (Freeze) — F rouge

- Un circuit gelé n'est plus signalé par un clignotement mais par un **F rouge** fixe, la case estompée et le niveau gelé en blanc (espace circuits, vues, liste des projecteurs), comme décrit dans la doc. *(Fait sur 0.10 en juin, reporté en 0.9.2.)* Plus de rafraîchissement permanent de l'écran tant que des circuits sont gelés.

### Show Change/Mem (CFG > main)

- **Fix : le clignotement des circuits différents de la mémoire en scène n'était fluide que si autre chose animait l'écran** (un beta faisait tourner un fader vide en boucle). Le rendu reste maintenant éveillé tant qu'un circuit diffère (≈ +2 % CPU sur PC, uniquement dans ce cas ; à vérifier sur Raspberry Pi).
- **Fix : tout clignotait parfois, « comme après un double GO »**. Un double GO — y compris un GO MIDI/Arduino/banger pendant un fondu avec *Midi Force GO*, Shift+GO, ou l'appel d'une mémoire en preset pendant un fondu — prend le mélange en cours comme nouvelle scène : tous les circuits différaient de la mémoire « en scène » jusqu'à la fin du fondu. Le clignotement est suspendu dans ce cas jusqu'à la fin du fondu.

### Sauvegarde rapide (Ctrl+S) — plantage

- **Fix : Ctrl+S fermait parfois WhiteCat brutalement, sans rien enregistrer** (signalé par un beta sur trois PC Windows 10, reproduit après une vingtaine de Ctrl+S). La sauvegarde rapide pouvait être exécutée par deux chemins, le premier arrivé gagnant : la boucle principale (sans risque) ou le timer 10 Hz. Dans ce dernier cas, `Save_Show()` dessinait « Saving ... » depuis le thread du timer pendant que la boucle principale dessinait aussi — le rendu SDL n'est pas thread-safe → crash aléatoire. Un seul chemin désormais, dans la boucle principale, avec suspension des threads de fond pendant la sauvegarde et retour au dossier de WhiteCat (comme le Save de la fenêtre Save). Validé : 100 Ctrl+S sans plantage.
- **Fix (probable) : plantage occasionnel au chargement d'une conduite.** Pendant un Load, les bangers (`do_bang`/`do_loop_bang`) et le suivi audio continuaient de tourner sans aucune garde, et un passage du ticker (crossfade, LFO, chasers, grids) déjà commencé allait au bout sur des données en cours de relecture. Les timers de fond comptent maintenant leurs passages en cours ; sauvegarde, chargement, rechargement wizard et imports ASCII attendent qu'ils soient terminés avant de toucher aux données, et les timers ne font plus rien tant que dure l'opération (bangers en boucle et suivi audio en pause une à deux secondes, comme les fondus l'étaient déjà).

### Séquentiel — temps décalés des numéros de mémoire

- **Fix : après un GO ou un défilement, les temps mettaient un moment à se recaler en face des numéros de mémoire** (sauf si un fader/grid en boucle animait l'écran). Les textes de temps sont calculés à 10 Hz après le rendu, sans redemander d'affichage : un rafraîchissement est maintenant demandé dès qu'ils changent.

### Divers

- **Fix : damper — valeur tronquée au lieu d'arrondie** : la position lissée était convertie en 0-255 par troncature (254,9 → 254), ce qui défavorisait le haut de course. Arrondi rétabli. *Rappel : avec un damper fort et un LFO rapide, le fader n'atteint pas les extrêmes — il suit le LFO avec un retard, c'est le principe du lissage.*
- **Édition inline des noms** : passer d'un champ de nom à un autre (double-clic sur un autre champ pendant une saisie) **valide** la saisie en cours au lieu de la perdre.
- **Fix : minifaders — bouclage `<` / `>`** : passait par un numéro de fader inexistant (hors bornes) avant de revenir au premier / dernier.
- **Espace circuits** : repères du scroller (vue Classical) alignés sur les vraies positions de défilement (1, 49, 97… 481) ; noms des vues mieux placés ; espacement entre vues ajusté.
- **Fix : accès hors limites** `Channel_View_MODE[16]` (boucle `<=` au lieu de `<` dans le rendu des vues, `procs_visuels_rebuild1.cpp`) — signalé par GCC.

---

## Version 0.9.1 (28 mai 2026 — Jacques Bouault)

### Portage Linux — corrections de bugs (profitent aussi à Windows et au Raspberry Pi)

- **Compatibilité SDL ancienne** : `KMOD_SCROLL` (SDL ≥ 2.0.18) et les hints DPI `SDL_HINT_WINDOWS_DPI_*` (SDL ≥ 2.24) sont désormais protégés par des gardes de version, permettant de compiler contre SDL 2.0.10 (Ubuntu 18.04). Le binaire Linux est ainsi compatible glibc 2.27 → fonctionne de Mint 19 / Ubuntu 18.04 / Debian 10 jusqu'aux versions les plus récentes.
- **Séparateurs de chemin** : 18 constructions de chemins utilisaient le séparateur Windows `\` codé en dur (saves, audio, import/export, plans, ressources). Sur Linux, ces antislashs devenaient des caractères littéraux dans les noms de fichiers (`saves\last_save` au lieu de `saves/last_save`), cassant la sauvegarde et le rechargement. Tous remplacés par `/` (valide sur Windows ET Linux).
- **Tableaux Arduino sous-dimensionnés** : `digital_limit` (127 → 128) et `analog_limit` (63 → 64) ne correspondaient pas à la taille de sérialisation utilisée par les `fread`/`fwrite` (128/64). Le chargement d'un show lisait un élément de trop → débordement mémoire (corruption silencieuse sur Windows, crash `__fread_chk` sur Linux).
- **Buffer overflow `do_sprintf_job`** : `string_ratio_x1x2[4]` était trop petit pour `sprintf("%.2f", …)` (toujours ≥ 5 octets). Débordement à chaque rafraîchissement → crash immédiat sous Linux (détecté par `_FORTIFY_SOURCE`). Buffer agrandi, valeurs de temps bornées dans `affichage_time_format`.
- **Diagnostic crash** : ajout d'un gestionnaire de signaux POSIX (SIGSEGV/SIGBUS/SIGFPE/SIGABRT) qui écrit la pile d'appel (backtrace symbolisé via `-rdynamic`) dans `wc_debug.txt`, facilitant le diagnostic des plantages sur le portage Linux/Pi.

### MIDI — Crossfade continu (sans raccrochage des potards)

- **Nouvelle option** dans l'onglet *MIDI PRESETS & OPTIONS* : **Continuous xfade**. Lorsqu'elle est activée, les potards X1/X2 (contrôles MIDI 491/492) permettent d'enchaîner les crossfades sans jamais avoir à les recharger :
  - **Descendre les deux potards** → le crossfade se déclenche (preset → stage), la phase bascule en "inversée"
  - **Remonter les deux potards** → le crossfade suivant se déclenche automatiquement, la phase revient en "normale"
  - Et ainsi de suite indéfiniment, en alternant descente et montée.

  En mode classique (option désactivée), le comportement existant est conservé : WC attend que les potards soient remontés ("GET UP MIDI FADERS") avant d'accepter un nouveau crossfade.

  L'option est sauvegardée dans le fichier show (`index_report_customs[71]`).

### MIDI — Configuration

- **4e onglet "MIDI CLOCK"** : les paramètres de l'horloge MIDI (BPM, encodeur, grille de tempos mémorisés) sont déplacés dans un onglet dédié. Cela libère de la place dans l'onglet *MIDI PRESETS & OPTIONS* pour accueillir les nouvelles options.
- **Layout 2 colonnes** dans l'onglet *MIDI PRESETS & OPTIONS* : les 9 options s'affichent sur deux colonnes au lieu d'une, évitant tout débordement de la fenêtre de configuration.
- **Fix : position du rond orange** de la roue de vitesse MIDI CLOCK au démarrage — le curseur était affiché en (0, 0) à l'ouverture car sa position absolue était calculée depuis un emplacement hardcodé de l'ancienne version. Le curseur est maintenant recalculé à chaque rendu depuis le centre de la roue.

### Cue list — Interface

- **Boutons ovales du bas élargis de 3 px** (50 → 53 px) : le label "Preset+" tient maintenant entièrement dans son bouton.
- **Grille plus contrastée** : les traits verticaux (séparation colonnes) et horizontaux (séparation lignes) passent de `alpha 0.5` à `alpha 0.35`, rendant la grille légèrement plus foncée et plus lisible.

### Banger

- **Fix : taille de sauvegarde des délais** (`banger_times_size`) : la valeur était `128×6×2` au lieu de `128×6`, causant un dépassement de tampon lors de la lecture/écriture du fichier `banger_times.whc` (le double des octets nécessaires étaient lus/écrits). Les fichiers existants se chargent correctement — seuls les 768 premiers floats (délais réels) sont lus, la portion excédentaire est ignorée.
- **Affichage val1/val2** : les colonnes val1, val2, action et délai ne s'affichent plus pour les événements de type 0 (vide), éliminant l'apparition de valeurs aberrantes dans les lignes non configurées.

### Circuits — Affichage des niveaux

- **Fix : latence des niveaux** dans la liste des circuits lors d'un mouvement rapide de fader. `Merger()` (qui calcule `bufferSequenciel` à partir des faders) tourne dans un timer SDL séparé à ~50 Hz : l'affichage pouvait donc avoir jusqu'à 20 ms de retard sur la valeur réelle. `Merger()` est maintenant appelé juste avant chaque dessin → les niveaux sont toujours à jour.

### Faders — REPORT (F3)

- **Champ titre pour le REPORT** : enregistrer un niveau stage dans un dock via F3 + clic affiche désormais le champ "Nom" dans la fenêtre de confirmation (comme STORE), et le nom saisi est appliqué au dock.
- **Confirmation par F3** : la fenêtre de confirmation d'un REPORT se valide avec **F3** (F1 reste réservé à STORE). Le filtre de saisie du champ nom laisse désormais passer F3.

### Fenêtre Save — Ascenseurs

- **Ascenseurs complets** : les ronds +/- des listes (import/export et shows) sont remplacés par un ascenseur identique à celui de la fenêtre audio — piste, flèches haut/bas, thumb déplaçable à la souris, et **défilement à la molette**. L'ascenseur n'apparaît que si la liste dépasse la zone visible.

### Fenêtre Save — Sélecteurs d'éléments

- **Entrées mortes retirées** : iCAT, MOVER et le slot vide "-" (fonctionnalités supprimées) disparaissent des sélecteurs de sauvegarde binaire et d'export PDF.
- **Réorganisation sans trou** : le sélecteur binaire est piloté par tableaux (label + index réel) et affiché en **3 colonnes de 11** ; le sélecteur PDF est nettoyé de la même façon. Les index de sauvegarde sont préservés → compatibilité totale avec les anciens fichiers show.

### Fenêtre MENUS — Réorganisation

- **Disposition par tableau** : les 5 colonnes codées en dur (inégales 5/3/5/5/3, avec des trous laissés par le retrait de Freeze/Exclude/Help) sont remplacées par une table unique partagée découplant la position d'affichage de l'action et de l'ID MIDI. Affichage en **4 colonnes de 4 + 1 colonne de 5**.

---

## Version 0.9.x (2026 — Jacques Bouault)

### Audio

- **Chargement OGG/FLAC sans glitch** : charger un fichier OGG ou FLAC dans un player ne coupe plus brièvement le son des autres players en cours de lecture. La cause était un verrouillage interne SDL (`SDL_LockAudio`) pendant le décodage, bloquant le callback audio. Les fichiers sont maintenant lus en RAM puis décodés de façon incrémentale dans le callback (stb_vorbis pour OGG, dr_flac pour FLAC), sans jamais acquérir le lock depuis le thread principal.

  **Limite RAM configurable** (défaut : 300 MB, réglable de 50 à 2048 MB dans *CFG menu → core cfg → Audio RAM OGG/FLAC*). Au-delà de cette limite, l'ancien comportement s'applique (glitch possible au chargement). La valeur correspond à la taille du fichier compressé sur disque, pas au PCM décodé. En pratique avec la limite par défaut :

  | Format | Durée max sans glitch |
  |---|---|
  | OGG 128 kbps stéréo | ~5 h |
  | OGG 256 kbps stéréo | ~2 h 45 |
  | FLAC 44100 Hz / 16 bits stéréo | ~52 min |
  | FLAC 44100 Hz / 24 bits stéréo | ~35 min |
  | FLAC 96000 Hz / 24 bits stéréo | ~16 min |

  Augmenter la limite permet de couvrir des fichiers plus longs, au prix d'une plus grande consommation de RAM au moment du chargement. La valeur est sauvegardée dans `user/config_core.txt` et prise en compte au prochain chargement de fichier (pas de redémarrage nécessaire).

- **Lecture MP3** : les fichiers MP3 de toute taille sont désormais lus correctement via minimp3 (streaming frame-by-frame). Auparavant, la lecture s'arrêtait après une fraction de seconde.
- **Durée des fichiers audio** : la durée totale affichée est maintenant correcte pour tous les formats (MP3 CBR/VBR, WAV, OGG…).
- **Affichage des temps en h:mm:ss** : la position, la durée totale, les points In/Out s'affichent maintenant au format heures:minutes:secondes au lieu d'un nombre décimal de secondes.
- **Courbe de volume logarithmique** : le fader de volume suit une courbe en v³ (loi cubique), ce qui correspond mieux à la perception sonore humaine.
- **Migration audio** : remplacement complet d'Audiere par SDL2_mixer + minimp3. Formats supportés : WAV, MP3, OGG, FLAC.

### MIDI

- **Multi-ports MIDI** : prise en charge de plusieurs interfaces MIDI simultanées.
- **Hotplug MIDI** : branchement/débranchement d'interfaces MIDI à chaud, sans redémarrage.
- **Stabilité MIDI** : les décrochages et déconnexions aléatoires d'interfaces MIDI présents avec l'ancienne bibliothèque (MidiShare) sont résolus.
- **Sauvegarde/restauration** : la configuration MIDI est sauvegardée dans le fichier show et restaurée au chargement. Les ports MIDI IN actifs (bitmask) et le port MIDI OUT sélectionné sont rétablis automatiquement au démarrage — le contrôleur est reconnecté sans intervention de l'utilisateur.
- **Migration MIDI** : remplacement de MidiShare (obsolète) par RtMidi.

### Circuits DMX

- **Molette souris** : la molette de la souris permet à nouveau de monter/baisser le niveau des circuits sélectionnés (fonctionnalité perdue lors de la migration SDL2, désormais restaurée).
- **Molette véloce** : plus la molette tourne vite, plus le niveau change rapidement (courbe quadratique, sans inertie).

### MIDI

- **Rafraîchissement des faders en mode idle** : lorsque WhiteCat était en mode veille (aucune interaction utilisateur depuis > 500 ms), les faders actionnés via MIDI n'étaient pas rafraîchis visuellement. Cause racine : `wc_dirty` est une variable `static` locale à chaque TU de compilation — `wc_notify_midi_activity()` appelé depuis `midi_CORE.cpp` mettait à `true` la copie de ce TU, invisible pour la boucle de rendu dans `MAIN.cpp`. De plus, la boucle était bloquée dans `SDL_WaitEventTimeout(100 ms)` et ne se réveillait pas à l'arrivée de données MIDI (événements non-SDL).

  Correction : `wc_notify_midi_activity()` pousse maintenant un `SDL_USEREVENT` via `SDL_PushEvent()` (thread-safe), qui réveille immédiatement `SDL_WaitEventTimeout`. Le handler `wc_handle_event()` s'exécutant dans le contexte de MAIN.cpp, il met à `true` la bonne copie de `wc_dirty` → la boucle principale redessine dès la prochaine itération.

### Performance

- **Réduction CPU — ticker intelligent** : consommation processeur nettement réduite grâce à un mode idle adaptatif et un cap à trois niveaux :
  - **60 fps** (16 ms) tant que l'utilisateur interagit (< 500 ms depuis le dernier événement souris/clavier)
  - **25 fps** (40 ms) pendant les animations automatiques (LFO, chasers, crossfade GO/GO BACK, dampers de faders)
  - **Idle quasi-total** (100 ms) dès qu'aucune animation n'est active

  Le ticker détecte précisément quelles animations sont réellement actives (LFO par canal — modes montée/descente et cyclique —, chasers en cours, passage GO/GO BACK, dampers) et ne signale des frames que si nécessaire. L'ancienne implémentation appelait `wc_request_refresh()` à chaque tick (50 Hz), maintenant le mode 25 fps en permanence même au repos.

  Mesures constatées : CPU 0,4–0,8 %, GPU 0 % au repos ; CPU 7–8 %, GPU 7–8 % pendant des LFOs actifs.

### Channel Views — refonte UI et corrections

- **Barre de menu circuits** : restructuration en deux rangées — rangée haute (boutons opérationnels) et rangée basse (sélecteur Ch.View). Les boutons Freeze et Exclude quittent la fenêtre MENUS et rejoignent la barre, à gauche du bouton BLIND. Le bouton Help quitte MENUS et s'affiche à droite du bouton MENUS. Tous les boutons sont décalés vers la gauche.
- **Sélecteur Ch.View** : les petits carrés passent de 12×12 px à 18×18 px, alignés verticalement avec les boutons Classical/Patched. Renumérotés de 1 à 15 (le carré 0 est remplacé par le bouton "Patched"). Espacement 23 px, numéros centrés en `petitchiffre`.
- **Numérotation des vues** : les vues sont désormais numérotées de 1 à 15 dans tous les affichages (menu, titres de vue, tooltips MIDI). Correction de la numérotation chargée depuis le fichier de sauvegarde (migration automatique des anciens noms "CHANNEL VIEW N+1" → "CHANNEL VIEW N" au chargement).
- **Vue Patched** : la vue 0 (Patched) n'affiche plus les circuits déjà assignés à une Channel View 1–15 — seuls les circuits patchés non encore affectés à une autre vue y apparaissent.
- **Titre de vue** : suppression de l'indicateur de nombre de circuits (petit chiffre en haut de chaque titre de vue).

### Interface & graphisme

- **Migration graphique** : remplacement d'Allegro + OpenLayer par SDL2. L'application tourne sans dépendance aux anciennes bibliothèques.

### DMX — Multi-interfaces

- **Sélection multiple** : plusieurs interfaces DMX peuvent être actives simultanément (ArtNet, Enttec Open, Enttec Pro, Sunlite). L'ancien bouton "Double DMX" est supprimé ; chaque interface est un toggle indépendant.
- **DMX King UltraDMX2 Pro** : corrigé — l'interface était détectée mais aucun DMX ne sortait. Causes : taille de trame incorrecte (514 octets au lieu de 513), format du port COM (`\\.\COMx` universel), détection registre étendue à `\Device\USBSER`.
- **Enttec Pro** : détection étendue aux drivers CDC génériques (en plus de FTDI).

### Interface & graphisme — corrections affichage

- **Trait MIDI pastille** : la ligne reliant les faders à leur pastille de retour MIDI s'arrête maintenant exactement sur le bord du cercle (correction géométrique — intersection paramétrique droite/cercle). Corrigé sur : faders, grand master, crossfaders (X1/X2) dans la cue list.
- **Épaisseur cercles** : `Circle::DrawOutline()` respecte désormais la valeur passée à `SetLineWidth()` (la valeur était ignorée dans le backend SDL2 — rendu toujours 1 px). Les boutons Go/GoBack/DoubleGo s'affichent avec une bordure 2 px.
- **Graduation cue list** : suppression des graduations (tirets + chiffres rouges 1.1 à 2.0) affichées à côté des crossfaders X1/X2.
- **Bloc debug** : suppression de l'affichage debug permanent (version, Focus, Over Window, Last_save, string_debug) visible dans l'interface principale.

### Banger

- **Hold-to-scroll sur les boutons banger** : maintenir le bouton gauche enfoncé sur les boutons de navigation banger (BANGER ++/--), de type d'événement et d'action déclenche maintenant un défilement automatique rapide (délai initial 400 ms, répétition toutes les 80 ms). Avant, un seul clic était enregistré quelle que soit la durée d'appui.

  Fichiers modifiés : `Src/banger_core.cpp`, `Src/MAIN.cpp`.

  Détails techniques :
  - Mécanique timer SDL (`SDL_GetTicks`) : seuil initial 400 ms + répétition 80 ms.
  - `wc_request_refresh()` appelé inconditionnellement (pas uniquement lors d'un fire) pour maintenir la boucle en mode actif (25–60 fps) pendant l'appui.
  - `wc_dirty = true` forcé dans la boucle principale (`MAIN.cpp`) à chaque itération où `check_graphics_mouse_handling()` est appelé, garantissant le rafraîchissement visuel à chaque frame pendant le maintien.

- **Flash des 6 ronds lors de l'activation** : les 6 cercles de la fenêtre banger flashent maintenant en rouge (comme le bouton "bang it") lorsqu'ils sont actifs. Deux corrections :
  - Affichage : les ronds utilisaient `CouleurSurvol` (couleur de survol statique) au lieu de `CouleurFader.WithAlpha(alpha_blinker)` (rouge pulsé).
  - Interaction : un clic direct sur un rond ne déclenchait pas le flash visuel (`do_light_bang_solo[lp]` non mis à jour côté GUI, contrairement au handler MIDI).

### Nettoyage — fichiers obsolètes supprimés

- **Sources C++** : `plot.cpp`, `generate_strings_arrays.cpp`, `dmx_enttec_pro_FTDI.cpp`, `dmx_ftdi_IN_test_enttec_pro.cpp`, `tracker_main14nov.cpp`, `help_2.cpp`, `WhiteCat_private.h`, `debug_informations.h`, `midi_affectation_table.h`, `enttec_pro_dmxin.exe`.
- **Anciennes bibliothèques** : sources et binaires Allegro 4.4.2, OpenLayer 2.1, Audiere 1.9.4, MidiShare 1.91 supprimés de `whitecatlib/`. Documentation OpenLayer (`doc_ol/`, 172 Mo) supprimée.
- **DLL obsolètes** dans le dossier build : `alleg44.dll`, `audiere.dll`, `libopenlayer.dll`, `mshare32.dll`, `msMMSystem.dll`. Log parasite `msMMSystem.log` (65 Mo) supprimé.

### UI / Séquenciel

- **Édition inline des noms et annotations dans la cue list** : un double-clic sur le nom ou la ligne d'annotation d'une mémoire (onstage, preset, mem_before_one, mémoires suivantes) ouvre un champ d'édition directement dans la cue list. La modification est validée par Entrée ou annulée par Échap. Le texte s'affiche en `petitchiffre` avec un scroll horizontal automatique si le contenu dépasse la largeur du champ.
- **Navigation curseur ← → dans tous les champs texte** : les flèches gauche/droite permettent de déplacer le curseur à l'intérieur du texte en cours de saisie, dans toutes les fenêtres d'édition — cue list (inline), fenêtre de confirmation W_ASKCONFIRM, et saisie numérique F5. La navigation est UTF-8 correcte (pas de coupure en milieu de caractère multi-octet). Le curseur clignote à 25 fps dans toutes ces fenêtres.
- **Saisie de numéro de mémoire** : la saisie d'un numéro supérieur à 999.9 affiche désormais un message d'erreur dans la fenêtre de confirmation ("Invalid memory number (max 999.9)") au lieu de tronquer silencieusement l'index. Aucune mémoire n'est créée en cas de dépassement.
- **Fenêtre W_ASKCONFIRM élargie** : largeur passée de 400 à 500 px pour accueillir les messages d'erreur sans débordement.
- **Colonnes Link / Bang / Gpl.1 uniformisées** : les trois colonnes passent à 30 px de large chacune avec un espacement égal de 3 px, libérant de la place pour la colonne texte. Le label "Banger" est raccourci en "Bang". Zones de clic et de survol recalées en conséquence.
- **Zone texte agrandie de 36 px** : largeur inscriptible passée de 148 px à 184 px (+24 px par réduction des colonnes Link/Bang/Gpl.1, +4 px par récupération de la marge droite de la boîte d'édition — sans déplacer aucun élément visible).

### MIDI — Crossfade continu (sans raccrochage)

- **Enchaînement crossfade X1/X2 sans recharger les potards** : nouvelle option dans l'onglet MIDI de la configuration. Lorsqu'elle est activée, le crossfade manuel via les potards X1/X2 (contrôles MIDI 491/492) fonctionne en mode alterné :
  - **Descendre les deux potards** → le crossfade se déclenche (preset → stage), phase bascule en "inversée"
  - **Remonter les deux potards** → le crossfade suivant se déclenche automatiquement, phase revient en "normale"
  - Et ainsi de suite, sans jamais avoir à recharger les potards.

  En mode classique (option désactivée), le comportement existant est conservé : WC attend que les potards soient remontés ("GET UP MIDI FADERS") avant d'accepter un nouveau crossfade.

  L'option `seq_midi_xfade_continuous` est sauvegardée dans le fichier show (index_report_customs[71]). La phase interne `seq_midi_xfade_inverted` est réinitialisée à `false` lorsque l'option est désactivée.

### Banger

- **Type 6 renommé Sequences → CueList** : le libellé "Sequences" est remplacé par "CueList" dans l'affichage du type de banger, la fenêtre de type Windows et le type de fader.
- **Validation val1 / val2 (CueList)** : val1 (partie entière) bornée à 0–999, val2 (décimale) à 0–9 — le popup reflète clairement les deux bornes.

### MIDI — Change Reaction

- **Ascenseur (scrollbar)** : remplacement des anciens boutons LineUp/LineDown par un ascenseur complet — piste, thumb draggable, flèches `^`/`v`. La liste de 128 entrées défile 10 par 10.
- **Flèches à répétition continue** : maintenir le bouton enfoncé sur `^` ou `v` scrolle en continu sans avoir à relâcher.
- **Scroll molette** : la roulette de la souris fait défiler la liste lorsque le curseur survole la zone Change Reaction.
- **Protection anti-clic** : les items de la liste ne changent plus de mode pendant le drag du thumb.

### Performance — Font cache (Phase 5)

- **Cache texte 4-way set-associatif** : remplacement du cache direct-mapped 512 slots par un cache 4-way LRU 2048 slots (512 sets × 4 ways). Sur un miss, le slot le moins récemment utilisé du set est évinc (horodatage `SDL_GetTicks()`), au lieu d'écraser aveuglément l'unique slot disponible. Réduit drastiquement le nombre de `SDL_DestroyTexture` / `SDL_CreateTextureFromSurface` par frame dans les vues denses (patch, séquenciel, faders). Empreinte mémoire : ~310 Ko (stable, pas d'allocation dynamique).

### Phase 4 — Découpage en TUs indépendants (en cours)

Extraction progressive des fichiers inclus par `#include <xxx.cpp>` dans MAIN.cpp
vers des TUs compilés séparément, avec leurs propres headers `.h`.

Fichiers extraits (session courante) :
- `faders_core_24.cpp` → `faders_core.cpp` / `faders_core.h`
- `arduino_core_6_UNO.cpp` → `arduino_core.cpp` / `arduino_core.h`
- `arduino_6_UNO.cpp` → `arduino_visu.cpp` / `arduino_visu.h`
- `CFG_config_panel_8.cpp` → `CFG_config_panel.cpp` / `CFG_config_panel.h`
- `midi_13.cpp` → `midi_functions.cpp` / `midi_13.h`
- `banger_core.cpp` → `banger_core.cpp` / `banger_core.h` (nom conservé)

Nouveaux wrappers audio (audio_core.h) : `player_op_is_playing`, `player_op_get_position`,
`player_op_get_length`, `player_op_get_repeat`, `player_op_loop_back_to`.

Fichiers non extractibles (contraintes techniques) :
- `audio_core.cpp` / `audio_visu.cpp` : `audio_backend.h` contient des implémentations concrètes (minimp3, stb_vorbis, dr_flac) sans garde d'inclusion → ne peut être inclus qu'une seule fois
- `keyboard_routines2.cpp` : utilise `wc_key_queue` (static dans `graphics_backend.h`)
- `graphics_rebuild1.cpp` : inclus après les gestionnaires d'événements SDL dans MAIN, ordre critique

### Corrections architecture (Phase 4 TUs)

- **Rendu texte invisible dans les TUs séparés — correction critique** : après l'extraction en TUs indépendants, tout le texte disparaissait dans toutes les fenêtres sauf la fenêtre principale. Cause racine : `wc_cache` et `wc_cache_mutex` étaient déclarés `static` dans `graphics_backend.h`, créant un symbole distinct par TU de compilation — chaque TU avait son propre pointeur initialisé à `nullptr`, au lieu de partager le pointeur alloué dans MAIN.cpp. Conséquence : `Font::Print()` cherchait dans un cache toujours vide et n'affichait rien. Aggravant : le PCH (`wc_tus.h.gch`) ne dépendait pas de `graphics_backend.h` dans le Makefile ; après modification de ce header, le PCH n'était pas régénéré et tous les TUs compilaient avec l'ancienne déclaration `static`.

  Corrections appliquées :
  - Migration de `wc_cache` / `wc_cache_mutex` vers le patron `WC_SKIP_GLOBALS` : définition concrète dans MAIN.cpp (sans `WC_SKIP_GLOBALS`), déclarations `extern` dans tous les autres TUs (avec `WC_SKIP_GLOBALS`).
  - Règle PCH du Makefile corrigée : `$(PCH)` dépend désormais de `$(SRC)/graphics_backend.h` en plus de `$(SRC)/wc_tus.h`, garantissant la régénération du PCH à chaque modification de ce header.

### Clavier / Saisie numérique

- **Touche `.` du pavé numérique** : la touche point du pavé numérique ne fonctionnait pas. Cause : `KEY_DEL_PAD` était mappé sur `SDL_SCANCODE_KP_DECIMAL` (scancode 220, variante claviers asiatiques) au lieu de `SDL_SCANCODE_KP_PERIOD` (scancode 99, standard USB HID). Corrigé dans `graphics_backend.h`.
- **Curseur clignotant en saisie numérique** : un curseur clignotant s'affichait dans la zone de saisie numérique (chiffres, niveaux…) alors qu'il ne doit apparaître qu'en mode saisie de nom/texte (F5, `index_type == 1`). Le curseur est désormais masqué en saisie numérique pure.
- **Saisie de temps décimaux** : taper `1.1` donnait `1.01 s` (1 centième) au lieu de `1.10 s` (1 dixième). La partie décimale est maintenant normalisée selon sa longueur : 1 chiffre après le point = dixièmes (×10), 2 chiffres = centièmes. Exemples : `1.5` → 1.50 s, `1.05` → 1.05 s, `1.10` → 1.10 s.

### Cue list — protection des interactions

- **Drag du ratio X1/X2 — isolation des zones** : glisser le curseur de ratio entre les deux crossfaders pouvait accidentellement déclencher d'autres éléments (GO, GO BACK, DOUBLE GO, bouton TOGETHER, pastilles MIDI out X1/X2/Speed, ronds de raccrochage MIDI, fader Speed). Principe de correction : chaque élément interactif de la fenêtre cue list ne répond désormais qu'aux clics dont l'origine (bouton enfoncé) est dans sa propre zone. Un drag entrant de l'extérieur est ignoré.

  Mécanisme : deux globaux `mouse_click_x` / `mouse_click_y` enregistrent la position du dernier `MOUSE_FLAG_LEFT_DOWN` (dans MAIN.cpp). Chaque élément vérifie que le clic initial est dans sa zone avant de traiter l'événement. Le flag `seq_ratio_drag_active` protège en plus les boutons GO / GO BACK / DOUBLE GO / TOGETHER contre les drags démarrant dans la zone du curseur de ratio.

### Technique (sans impact visible direct)

- Compilation avec GCC 5.1.0 (MinGW portable dans `tools/`).
- Build 100 % portable par chemin relatif (`build.bat`).
- Intégration VSCode (build `Ctrl+Shift+B`, debug F5).
- **Signatures** : les 10 fichiers modifiés portent la signature `Jacques Bouault - arpschuino.fr - 2026` dans leur en-tête.
- **Indentation** : reformatage clang-format (4 espaces, style LLVM, col. 120) sur les 10 fichiers modifiés.

