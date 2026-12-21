# WhiteCat — TODO

## 🔄 REPRISE DE SESSION (23/07/2026 — poste Windows → atelier Linux)

**Contexte** : session de debug multi-sujets. Reprise prévue sur un AUTRE poste (Linux, atelier).
Tout est poussé sur GitHub (`arpschuino`) — canal fiable entre postes. **Ne pas se fier à Nextcloud pour le dépôt git** (risque de conflit `.git`) : faire `git pull` / `git push`.

### État du travail
- **Fix crash faders (BUG_FADER, Olivier, Linux)** — `detect_dock_used()` (core.cpp) renvoyait une variable NON initialisée quand aucun dock sélectionné n'est atteint dans `[0, nb_docks[` → index poubelle → OOB, **fatal sous Linux, bénin sous Windows**. Fix = `int thedockused=0;`. Cause pour BUG_FADER : le fader 9 a son unique dock sélectionné en position 6, inatteignable si `nb_docks<6`. **Commité sur 0.10** (voir git log). À faire : **backport 0.9.2** + binaire Linux pour Olivier confirme.
  - Défense en profondeur écartée : la sentinelle `ChaserAffectedToDck=999` (init "dock vide", faders_operations.cpp:140) est LÉGITIME, pas une corruption — la borner casserait des données saines. Le vrai blindage serait de garder à la *lecture* (~15 sites faders_visuels/minifaders) — chantier séparé si besoin.
- **Slots nommés (devices)** — WIP non commité : `channel.h`, `gdtf_import.cpp`, `patch_core.cpp`, `fixturectl_visu.cpp`. Sauvegardé sur la branche GitHub **`backup-wip-0.10-slots`**. **À tester à froid** (import GDTF à crans → roller + nom de slot + ◄►).
- **Fix bouclage séquence +/- (Olivier)** — commité 0.10 `b592eb04` (7 boucles, modulo, 0.0/999.9 + gel possible). **À backporter en 0.9.2**.

### 🐧 Bug À TRAITER DEMAIN SUR LINUX (ne se reproduit pas sous Windows)
- [ ] **Faders : progression saccadée au début d'un saw (LFO) et au clic sur Loop (1 ou tous docks), y compris sur une tranche non concernée. Moindre avec plusieurs cœurs. Sortie DMX OK (cosmétique).**
  - Diagnostic : problème de **cadence de rendu / ordonnancement de threads**, pas de logique. L'`ticker()` (do_lfos, chasers, grids) tourne sur un **thread de timer SDL** (`install_int_ex`→`SDL_AddTimer`, graphics_backend.h:242) ; le rendu dort dans `SDL_WaitEventTimeout` et est réveillé par `SDL_PushEvent` de `wc_request_refresh()`. Sur peu de cœurs, contention thread ticker/rendu → réveil tardif → saccade. « Au début » = latence transition idle(10fps)→actif(25/30fps).
  - **À tester sur Linux** (instrumenter les temps de frame) — 3 suspects :
    1. **vsync** : renderer tente `SDL_RENDERER_PRESENTVSYNC` d'abord (graphics_backend.h:2472) ; comportement Mesa/Linux ≠ Windows. Tester vsync OFF ou délai de frame fixe.
    2. **flood d'événements** : ticker pousse ~50 `SDL_PushEvent`/s → engorge la queue du thread principal sous peu de cœurs.
    3. **ordonnancement timer SDL** vs rendu piloté par horloge sur le thread principal.
  - Priorité BASSE (cosmétique, Linux-only, dépend de la charge).

### Rappels environnement (à refaire sur le poste Linux atelier)
- Ajouter les exclusions Nextcloud (`%APPDATA%`/`~/.config/Nextcloud/sync-exclude.lst`) : `last_save`, `wc_debug.txt`, `*.o *.d *.gch *.ii` — sinon conflits de synchro. Cf. section "Environnement" plus bas.
- Token GitHub en clair dans `.git/config` — à révoquer/remplacer (credential helper).

---

## 🐞 Bugs à corriger

- [ ] **Reset show : vérifier que chaque partie remet tout à plat** (21/12/2026) — la partie « contenu des faders » oubliait le marche/arrêt et le type du damper (corrigé dans `GlobInit`, core.cpp). Comparer, partie par partie (séquentiel, chasers, bangers, grilles, écho, audio, MIDI…), ce que `save_show.cpp` enregistre avec ce que `GlobInit` remet à zéro.

- [x] **Latence dans l'affichage des temps de la séquence** — CORRIGÉ (09/07) : le rendu était en cap idle → `affect_time_entry_to_mem` recalcule (`do_sprintf_job`) + force le refresh (`wc_request_refresh`), et idem après les paires délai/temps de la touche « L ». Au passage : saisie « 80 » → 1:20 (report des secondes ≥ 60 sur les minutes) et nettoyage du flag mort `someone_changed_in_sequences`.

## ⚠️ À faire avant chaque release

- [ ] **Sync doc/** : la copie d'exécution (`whitecatbuild/build/white_cat_for_mingw/doc/`, hors git) est la doc de travail, **au niveau 0.10** (devices compris). Avant de committer/pusher, la refléter dans `doc/` (miroir : supprime aussi les fichiers retirés), puis vérifier les images cassées et la casse des noms (GitHub Pages est sensible à la casse) :
  ```
  robocopy whitecatbuild\build\white_cat_for_mingw\doc doc /MIR
  ```
  **Branche 0.9.2** : ne PAS faire ce miroir tel quel. Reprendre le contenu sans les pages devices (`espace_circuits_patch_devices*.html`), leurs captures (`GDTF_share_window.png`, `patch_a_device_windows.png`, `patch_window_device.png`, `unpatch_device.png`) et les liens qui y mènent (`espace_circuits*.html`, `espace_circuits_patch*.html`) ; damper : pas de « 16 bits » (cf. commit `e725a50`). Pour une release 0.9.2, livrer la doc depuis `doc/` de la branche 0.9.2, pas depuis la copie d'exécution.
  **Repère 0.10** (règle du 28/11) : dans une page commune aux deux versions, tout ajout propre à la 0.10 commence par le badge `<span class="wc-v010" …>0.10</span>` (style en ligne, cf. `wizard.html`)  ; une page entièrement 0.10 (absente de la doc 0.9.x, ex. Control Fixtures) n'a ni badge ni bandeau. Simple repère pour le lecteur — au moment d'aligner la doc 0.9.2, chercher `wc-v010` liste ce qu'il ne faut pas reprendre.

---

## Bugs / Fonctionnalités incomplètes

- **Gélatines : fichiers corrigés le 16/12/2026 à reporter dans le kit de build (nouvelle version, ne pas remplacer v1) et en 0.9.2** (`ressources/gel_list_num_order.txt` et `gel_list_designer_order.txt`, hors git) : Rosco recalculées (couleur depuis la table ARRI Orbiter gel → xy en 3200 K, transmission du catalogue Rosco, format 0-255 au lieu de %), GamColor 365 Warm Straw bleu 285 → 185.

- [x] **Bug corrigé : Flash** — l'affichage ne redescendait pas immédiatement au relâchement (rendu maintenu quelques frames après la fin du flash) ; le flash était lissé par le damper (écrit `Fader` + snap damper → instantané) ; `LevelFaderBeforeFlash` 8→16 bit. Commit `af49c894` (0.10), backporté 0.9.2 `da241d08`.
- [x] **Bug corrigé : affichage du premier circuit sélectionné** — vue classical, `set_channel_scroll()` plaçait la 1re rangée de chaque page de 48 sous la barre Ch.View (Y=36 < clip ~53) ; offset -3 sur tous les paliers. Commit `af49c894` (0.10), backporté 0.9.2 `da241d08`.
- [x] **Bug corrigé : plantage ticker `gridder_prepare_cross`** — `grid_in_preset` hors bornes → accès `grid_times`/`grid_levels` hors tableau → crash (access violation, thread ticker). Bornage (grille 0-127, pas 0-1023) + log 1re occurrence. Commit 0.10 `73b896da`, backport 0.9.2 `dad76582`.
- [x] **Résolu — cause amont du garbage `grid_goto` (559903)**. Enquête : save/load `grid_goto` corrects (`*sizeof(int)`) ; défaut BSS = 0 (pas -1 ni 559903) ; aucune écriture normale ne produit 559903 → le garbage était **dans le fichier show** (donnée legacy, session passée). Confirmé : **non reproductible** sur show neuf ni en ré-essayant après assainissement. Fixes : (1) **borne haute au test goto** (grider_calcul.cpp:269, grille ≤127 / pas ≤1023 → goto corrompu ignoré, progression normale) ; (2) **assainissement au chargement** (save_show.cpp : grid_goto hors plage → -1, rapport « Sanitized N »). + clamp ticker d'hier. Trois couches défensives.
- [ ] **(optionnel, soft sain) auditer `copy_grid_partially` / `insert_steps`** (grider_calcul.cpp) : la copie/insertion de plages de pas pourrait lire/écrire `grid_goto`/`grid_times`/`grid_levels` au-delà du pas 1023 si la plage n'est pas bornée → lecture OOB propagée (candidat théorique à l'origine du 559903 d'un vieux show). À vérifier + borner si besoin. Aussi : initialiser `grid_goto` à -1 au démarrage (défaut correct = pas de goto, au lieu de BSS=0 = « goto grille 0 »).

- [ ] **Devices : attributs non pilotés (paramètres de projecteur inutilisés)** — l'import GDTF ne mappe qu'un sous-ensemble (`Dimmer/Pan/Tilt/RGBW/Zoom/Shutter1`) ; tous les autres canaux (gobo, prisme, roue de couleur, CTC, focus, iris, control/function, macros…) deviennent `ATTR_RAW` (réservés au footprint, sortie 0, **non pilotables** dans Control Fixtures). À terme : étendre `wc::AttrId` (channel.h) + le mapping (`attr_from_gdtf` dans gdtf_import.cpp) + les rouleaux (fxc_* fixturectl_visu.cpp), et gérer les canaux à **valeur par défaut** (ex. Control « Idle », Shutter « open »). Signalé par Jacques (12/07).

- [ ] **Simplifier l'écran d'accueil / l'affichage de la version au démarrage** : le splash défile trop vite, le numéro de version (`versionis`) n'est pas lisible humainement. Repenser durée / lisibilité / position (cf. `show_title()` dans core.cpp et le splash de chargement `save_load_print_to_screen`).
- [ ] **Optimisation RAM des mémoires et du Wizard** (surtout pour Raspberry Pi 3, 1 Go). Tableaux fixes 16 bit en RAM non compressée, ~10 Mo chacun quelle que soit la taille de la conduite : `Memoires[10000][514]`, `Memoires_devval[10000][514]`, et les presse-papiers Wizard `Wiz_Memoires` + `Wiz_Memoires_devval` (ajouté 23/11 pour que Wizard MEM déplace aussi les attributs de fixtures). Pistes : allocation paresseuse par mémoire (patron `GridLevels` de grid_levels : bloc alloué à la 1re écriture non nulle), presse-papiers Wizard limités aux mémoires de la plage traitée, `Memoires_devval` restreint aux outputs qui portent des attributs. Cf. FIXTURES_ROADMAP principe 3 ter (tableaux fixes → structures dynamiques).
- [ ] Réorganiser la fenêtre MENUS (Call_everybody_5.cpp → Menus()) : Freeze et Exclude retirés, Help retiré → revoir la mise en page des colonnes restantes
- [x] **Documenter le DAMPER de fader** (bouton « ~ » en bas de chaque fader, faders_visuels.cpp:49 `fader_damper_commands` ; Decay/Delta/Mode). Section ajoutée dans `doc/espace_faders2.html` (FR). Reste : version EN (`espace_faders_eng.html`).
- [ ] **Refaire proprement toute la doc des faders** : la doc actuelle (`espace_faders2.html`, DokuWiki 2012) est ancienne et incomplète (damper ajouté à la main, captures à refaire, fonctionnalités récentes manquantes). Reprendre l'ensemble proprement (FR + EN), captures d'écran à jour, 16 bit.
- [x] **Faders & masters en 16 bit (option A)** — FAIT (commit `a57f6ae8` sur 0.10-devices) : `Fader[48]` 16 bit + interpolation de courbe + damper 16 bit + toutes intégrations. Cf. mémoire `crossfade-16bit-plan`. Reste à tester : save→reload, echo/grid snap.
- **Stockage des scènes en 16 bit — vers le 16 bit TOTAL** (⚠️ FONDAMENTAL têtes mobiles). Objectif validé avec Jacques : **16 bit complet et total** à terme. Approche par étapes (échafaudage 8 bit tag `[mem16 s1]` à retirer au fil des stages) :
  - [x] **Phase A — Mémoires (cues) 16 bit** — FAIT. `Memoires` (+`Wiz_Memoires`, buffers temp wizard) → `unsigned short`. Enregistrement/rappel/playback 16 bit direct. Save/load : nouveau `memories16.whc` (16 bit) + fallback `memories.whc` 8 bit ×257 pour vieux shows (décision : **16 bit seul**, pas de double écriture). **Dock mémoire d'un fader** → sortie 16 bit directe (`_mem16`, comme echo/grid). Copier/coller wizard 16 bit.
  - [x] **Stage B0 (PRÉREQUIS) — `grid_levels` en allocation paresseuse par grille** — FAIT (0.10-devices). Classe `GridLevels` (grider.h) : 128 pointeurs de bloc, bloc `[1024][513]` alloué (`calloc`) à la **1re écriture non nulle** ; grille inutilisée = `nullptr` = 0 octet. Syntaxe `grid_levels[g][s][c]` **préservée** via proxys inline `GridP`/`Row`/`Cell` (écrire 0 dans une grille vide = no-op → save/load/clears n'allouent que les grilles utilisées). **Perf** : boucle chaude crossfade (grider_calcul.cpp:444) avec pointeurs de ligne cachés (grille vide → ligne de zéros statique) = **branchless, sans multiplication d'index** (plus rapide que le tableau brut) ; save/load par `memcpy`/`memset` de bloc (`.block()`/`.ensure_block()`/`.free_block()`). Diagnostic `ADDR MAP` (MAIN.cpp) adapté. **Blocs restent `unsigned char` (8 bit)** — le passage en `unsigned short` est le Stage B. ⚠️ Effet de bord traité : l'ancien tableau contigu tolérait les index légèrement hors bornes (lecture grille voisine) ; les blocs séparés plantent → garde `gr_st_selected>0` sur l'aperçu « step précédent » (grider_visu.cpp:491). Validé : crossfade, édition/copie, save→reload, grille vidée.
  - [x] **Stage B — Grid players (endpoints)** — FAIT (0.10-devices). `grid_levels` (+`temp_grid_levels_for_save`) en `unsigned short` (16 bit, alloc paresseuse conservée). Captures sans `lvl_to_dmx8` (saisie/blind/faders/séquentiel/mémoire/snap fader, grider_core.cpp + banger_core.cpp). Crossfade + `refresh_step_in_player` sans `×257`. Compat : nouveaux `grids_levels16_*.whc` + fallback `grids_levels_*.whc` 8 bit ×257 (memset si absent → grilles libérées). Affichages (survol/viewer/PDF) : `LVL_MAX`, alpha /65535, `lvl_to_pct`, casts variadic (proxy Cell). Validé : peinture, Ctrl+molette, crossfade, snap/mémoire, save→reload.
    - [x] **Édition case par case en 16 bit** — FAIT. toggle case `0 ↔ 65535` ; entrée `%` → `wc::pct_to_lvl` (clamp 100) ; entrée DMX → `wc::dmx8_to_lvl`. **Ctrl+molette sur la case survolée** = retouche fine ±1/cran (accel jusqu'à 45) : bloc gated dans channels_core.cpp (comme le bloc fader), **consomme la molette** (`return 0`) pour ne pas piloter les circuits ; cible publiée via `grid_wheel_hover_player` (reset/frame). Overchan (grider_visu) : % exact / DMX 8 bit.
      - **Note d'architecture (horizon devices, À GARDER)** : le `%` est l'unité indépendante de la résolution ET du paramètre (« pan 50 % », « dimmer 22 % » ; un circuit = à terme level + pan + tilt…). L'écriture de case reste centralisée (peinture + Ctrl+molette) → futur point d'accroche « écrire la valeur du paramètre P d'un device » plutôt que « niveau du canal C ». Éviter une « vue DMX16 » qui raisonne canal.
  - [x] **Stage C — Wizard (maths)** — FAIT (0.10-devices). Set/Add/Reduce en 16 bit natif : Set % via `pct_to_lvl` (plus de `×2.55`) ; Add/Reduce sans round-trip 8 bit du niveau courant (finesse conservee), clamps 0-65535 ; vue DMX via `dmx8_to_lvl`. Wrappers `[mem16 s1]` retires de wizard_operations.cpp. Validé.
  - [x] **Stage D — Chasers 16 bit** — FAIT. `TrackContains`/`TracksBuffer`/`MergerBufferChasers` (déjà des `int`, type inchangé) portent maintenant du 16 bit. Écritures 16 bit direct (mémoire/stage/blind/faders) ; la math de sortie `/127×track_level` normalisait déjà par `track_level/127` → marche telle quelle. **Dock chaser d'un fader** → sortie 16 bit directe (`_chaser16`). Affichages/PDF en 8 bit (conversion). Compat : nouveau `chaser_trackcont16.whc` + fallback vieux shows ×257.
  - [ ] **Stage E — Export/import ASCII** : format texte 8 bit (wrappers `[mem16 s1]` saves_export_import.cpp). Étendre le format (ex. hex 16 bit) pour fidélité WhiteCat↔WhiteCat — ⚠️ casse l'interchange avec d'autres logiciels (à décider).

  → À rattacher au modèle Fixture (qui saura qu'un attribut est 16 bit). Cf. mémoires `fixtures-patch-model`, `crossfade-16bit-plan`, `memoires-16bit-bottleneck`.

---

## Idées (non prioritaires)

- [ ] **Lumière pilotée par le son** (suggestion d'Olivier, 21/12/2026) : le niveau sonore des lecteurs audio (AudioPlayer) module un ou plusieurs faders / mémoires / circuits. Il faut mesurer le niveau (enveloppe) dans le mixeur SDL, puis l'exposer comme source (macro de circuit, dock de fader ou assignation). Pas prioritaire.

## Interop ASCII — export/import Eos & Congo/Cobalt

Import Eos/Congo (cue list, patch 8/16 bit, masters, noms) ✅ ; export Eos-flavored ✅ ; export Congo/Cobalt par template-splice (cues+patch+masters+délais) ✅. Reste :
- [ ] **Tester les délais de cue dans Eos** — confirmés OK côté Congo (`DOWN <temps> <délai>`, valeurs assainies). Vérifier qu'Eos les **importe** bien ET que notre **export Eos** les écrit correctement.
- [ ] Export Congo : nettoyer la ligne `PATCH 1` **vide** en fin de patch (cosmétique).
- [ ] Export Congo : **shipper `congo_template.asc`** dans un dossier tracké (actuellement gitignoré, dossier build synchro Nextcloud) pour une vraie release.
- [ ] **Devices** multi-paramètres (import Eos `$Patch` perso >1 param ; Congo `$CHANNELDATA`/`$DEVICEMODEPAGE`) → chantier Fixtures. Visu bandeau device dans la grille Patch déjà démarrée (v1 dimmers 16 bit).

---

## Phase 4 — vérifications post-extraction TU

### À vérifier : procs_visuels_rebuild1.cpp
- [x] Clic sur la croix (X) d'une fenêtre → ferme bien la fenêtre
- [x] Clic sur le bouton M → déplace bien la fenêtre
- [x] `detection_over_window` : passer la souris sur chaque fenêtre ouverte → focus correct
- [x] Déplacer plusieurs fenêtres différentes (trichromie, séquentiel, patch…)
- [x] `logical_channelspace` : scroll circuits en vue classique et en vue preset
- [x] `check_graphics_mouse_handling` : vérifier que les interactions souris fonctionnent dans chaque fenêtre ouverte (faders, banger, audio, grider, chasers…)

### À vérifier : dmx_functions.cpp (ex dmx_functions_13)
- [x] Sortie DMX ArtNet : les circuits s'allument correctement
- [ ] Sortie DMX Enttec Open : idem (si interface dispo)
- [x] Sortie DMX Enttec Pro : idem (si interface dispo)
- [x] Crossfade GO : le passage de mémoire se fait bien (niveaux, timing)
- [x] GO BACK : retour à la mémoire précédente OK
- [x] LFOs : un fader avec LFO actif monte/descend correctement
- [x] Merger : HTP faders + séquentiel → résultat correct sur les circuits
- [ ] DMX IN (Enttec Pro IN ou Sunlite) : réception et affectation à un dock

### Phase 4 — fichiers TU restants à extraire
- [x] saves_export_pdf2.cpp
- [x] save_show.cpp (ex save_show_13.cpp)
- [x] logicals_intres.cpp
- [x] wizard.cpp
- [x] video_tracking_core.cpp
- [x] faders_core_24.cpp → faders_core.cpp
- [x] arduino_core_6_UNO.cpp → arduino_core.cpp
- [x] arduino_6_UNO.cpp → arduino_visu.cpp
- [x] CFG_config_panel_8.cpp → CFG_config_panel.cpp
- [x] midi_13.cpp → midi_functions.cpp
- [x] banger_core.cpp → banger_core.cpp / banger_core.h

### À vérifier : banger_core.cpp
- [x] Bang "bang it" : clic sur le bouton → flash rouge des 6 ronds + action
- [x] Bang depuis mémoire (do_send_bang) : rappel mémoire avec bang associé
- [ ] do_go_back_bang : retour au banger précédent
- [x] Chrono_Reset : reset du chrono dans la fenêtre time
- [ ] do_loop_bang : banger en boucle → cycle continu sans blocage
- [x] do_logical_fenetre_banger : ouvrir la fenêtre banger, interagir avec les boutons (hold-to-scroll ajouté sur ++/--, type, action)

### À vérifier : midi_functions.cpp (ex midi_13)
- [x] Envoi MIDI CC depuis un fader (fader MIDI out)
- [x] Réception MIDI CC → déplace un fader
- [x] Note ON/OFF depuis launchpad → action correspondante
- [ ] simulate_midi() : déclencher une action MIDI simulée depuis menu
- [ ] clock_wheel : tempo MIDI ticker visible et fonctionnel
- [x] do_midi_config : ouvrir la fenêtre de config MIDI, changer un port, sauvegarder

### À vérifier : faders_core.cpp (ex faders_core_24)
- [x3333] Déplacer un fader à la souris → niveau circuit OK
- [x] LFO sur fader : oscillation visible (testé — montée/descente + cyclique)
- [ ] Lock preset : verrouiller/déverrouiller un fader
- [x] Dock fader : affecter une mémoire à un fader

### À vérifier : arduino_core + arduino_visu
- [ ] Connexion Arduino sur port COM → données reçues (analog/digital)
- [ ] arduino_do_digital_out_whitecat : envoi digital vers Arduino
- [ ] do_arduino_config : affichage de la fenêtre de config Arduino

### À vérifier : validation banger val1/val2 (banger_core.cpp)
- [x] Fader (type 1) : val1 = 1 à core_user_define_nb_faders → popup si dépassement
- [ ] MIDI (type 2) : val1 = Ch.Midi 0-15 (actions 0-4) ou 0-127 (actions 5+) ; val2 = 0-127 ou 0-1 selon action → popup
- [ ] Windows (type 3) : val1 ≤ 128, val2 = 0-1440
- [x] Alarm (type 4) : val2 = 0-1
- [ ] Audio (type 5) : val1 = 0 à index_nbre_players_visibles ; val2 = 0-126 (fichier, actions 1/3), 0-127 (vol/pan/pitch), 0-1 (autres) — **vérifier borne haute fichier (0 ou 1 indexé ?)**
- [x] Sequences (type 6) : val1 ≤ 999
- [ ] Chasers (type 7) : val1 = 1 à core_user_define_nb_chasers
- [ ] MiniFaders (type 8) : val1 ≤ core_user_define_nb_faders, val2 = 0-1
- [ ] Chrono (type 10) : val1 = 0-2
- [ ] SetBanger (type 12) : val1 ≤ 128, val2 = 0-1
- [ ] MidiMute (type 13) : val1 ≤ core_user_define_nb_faders, val2 = 0-1
- [ ] GridPlayer (type 14) : val1 ≤ 127
- [ ] Hardware (type 15) : val1 = 0-1, val2 = 0-50 (port COM)
- [ ] Draw (type 17) : val1 = 1-6

### Phases suivantes
- [x] **Ticker intelligent** — wc_request_refresh() ciblé (LFO/chasers/GO/dampers) + cap 3 niveaux (60/25/idle fps)
- [x] **Correction PCH Makefile** — graphics_backend.h ajouté comme dépendance du PCH
- [x] **wc_cache global WC_SKIP_GLOBALS** — rendu texte restauré dans tous les TUs
- [x] **Phase 5** — Font cache 4-way set-associatif LRU (2048 slots, éviction LRU par SDL_GetTicks)
- [x] **Phase 6** — Dirty rects (texture cache + wc_bg_dirty + wc_win_dirty + throttle 67ms → 33% → ~18% CPU)
- [ ] **Phase 7** — Port Linux / Raspberry Pi 3

---

## Phase 7 — Port Linux / Raspberry Pi 3 / macOS

Cibles :
- **Linux x86** (Ubuntu/Debian) — étape intermédiaire avant Pi
- **Raspberry Pi 3** (Cortex-A53, 1GB RAM, VideoCore IV, RPi OS Lite + X11)
- **macOS** (Apple Silicon + Intel, Homebrew SDL2)

### 7a — Audit dépendances Windows
- [ ] Inventaire de tous les `#include <windows.h>` / `<winsock2.h>` dans le code
- [ ] Liste des appels Win32 : `GetModuleFileName`, `FindFirstFile/NextFile`, `WSAStartup`, `SetUnhandledExceptionFilter`, `FTD2XX`, serial COM
- [ ] Identifier ce qui peut être gardé avec `#ifdef _WIN32` vs ce qui doit être réécrit

### 7b — Build system Linux
- [ ] Makefile Linux (GCC, SDL2, RtMidi ALSA, SDL_mixer, SDL_ttf, SDL_image)
- [ ] Retirer `-mwindows`, `whitecat_res.o`, FTD2XX.lib du link Linux
- [ ] Premier objectif : **compiler sur Linux x86** (Ubuntu/Debian) avant de cibler Pi
- [ ] Makefile ARM pour Pi 3 (cross-compile depuis Linux x86 ou compilation native)

### 7b-mac — Build system macOS
- [ ] Makefile macOS (Clang, SDL2 via Homebrew, RtMidi CoreMIDI, SDL_mixer, SDL_ttf, SDL_image)
- [ ] Retirer `-mwindows`, `whitecat_res.o`, FTD2XX.lib du link macOS
- [ ] Gérer Universal Binary (arm64 + x86_64) ou cibles séparées

### 7c — Portabilité chemins et fichiers
- [ ] `GetModuleFileName` → `/proc/self/exe` (Linux) / `dladdr` ou `NSBundle` (macOS)
- [ ] Séparateurs `\` → `/` dans les chemins (save/load, chemins relatifs)
- [ ] `FindFirstFile/FindNextFile` → `opendir/readdir` POSIX (Linux + macOS)
- [ ] Dossier temporaire (`GetTempPath`) → `/tmp`

### 7d — Portabilité réseau Art-Net
- [ ] `winsock2.h` / `WSAStartup` / `WSACleanup` → POSIX `sys/socket.h` (Linux + macOS)
- [ ] `SOCKADDR` → `struct sockaddr_in`
- [ ] Wrapper `#ifdef _WIN32` / `#else` dans network_artnet_3.cpp

### 7e — DMX Linux
- [ ] FTD2XX.lib (Windows-only) → sur Linux : `/dev/ttyUSB0` via libftdi ou driver kernel FTDI
- [ ] Option court terme : désactiver DMX USB hardware sur Linux, garder Art-Net (aucune lib externe)
- [ ] Enttec Pro / Enttec Open / DMX King : implémenter backends Linux si interfaces disponibles

### 7e-mac — DMX macOS
- [ ] FTD2XX.lib → libftdi (Homebrew) ou D2XX macOS d'FTDI (dylib macOS officielle)
- [ ] Option court terme : désactiver DMX USB hardware sur macOS, garder Art-Net
- [ ] Serial : `/dev/tty.usbserial-*` ou `/dev/cu.usbmodem*` (Arduino)

### 7f — Divers
- [ ] Retirer `SetUnhandledExceptionFilter` (Win32) → garder `signal(SIGABRT)` déjà en place
- [ ] Icône application : ressource `.rc` Windows → `.icns` macOS / pas nécessaire sur Linux
- [ ] OpenCV : rebuilder 2.4.8 pour ARM, ou désactiver `W_TRACKINGVIDEO` sur Pi/Mac (non bloquant)
- [ ] Serial Arduino : vérifier si le code COM est POSIX-compatible (`/dev/ttyACM0` Linux, `/dev/cu.*` macOS)
- [ ] RtMidi : CoreMIDI sur macOS (déjà supporté par RtMidi ✅), ALSA sur Linux ✅

### 7g — Test et tuning Pi 3
- [ ] Compiler nativement sur Pi 3 (RPi OS Lite, `sudo apt install libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev libsdl2-mixer-dev`)
- [ ] Mesurer les temps de render réels (fond, fenêtres, hover)
- [ ] Ajuster throttle / cap FPS si nécessaire pour le VideoCore IV
- [ ] Valider : MIDI ALSA, DMX Art-Net, audio SDL_mixer

### 7h — Test macOS
- [ ] Compiler sur macOS (Homebrew : `brew install sdl2 sdl2_ttf sdl2_image sdl2_mixer`)
- [ ] Valider RtMidi CoreMIDI, Art-Net POSIX, audio SDL_mixer
- [ ] Tester sur Intel et Apple Silicon (arm64)

## Paquets Windows — chemins trop longs (retour de Dominique, 20/12/2026)

- [x] `ressources/arduino/` (exemples aux noms jusqu'à 182 caractères) dépassait la limite Windows de 260 caractères une fois décompressé (erreur 0x80010135). **Fait le 20/12/2026** : paquets Linux/Mac automatiques -> `ressources/arduino.zip` ; pour les paquets Windows faits à la main : `python scripts/zip_arduino.py DOSSIER_DU_PAQUET` avant de zipper. Reste : l'appliquer aux prochains paquets Windows (et au kit de build).

## Doc — captures à refaire (pages faders reprises le 18/12/2026)

- [ ] **Espace Faders** (`espace_faders2.html`) : `descriptif_fader.png` (sans numéro jaune ni damper), `faders_hipass.jpeg`, `midi_do_orders_affect.jpeg` (ancienne page de config MIDI), et plus généralement les captures de 2014 (docks, LFO, StopPos, Lock, accéléromètre, courbe, MIDI). Fait : `faders_direct_chan.png`.
- [ ] **FX modes** (`fx_modes.html`) : `faderfx_sur_seq.png`, captures Fgroup. Fait : `faders_fx_choice.png`. Schéma des calques dessiné dans la page (l'ancien `synopt_buffer.jpeg` est gardé dans doc/ pour l'instant).
- [x] **Liste / Channel Macros** (`liste.html`, refaite le 22/12/2026) : fait `list_button_2.png` et `list_window.png`. `channel_macro_audiopl.jpeg` n'est plus utilisée (à retirer de doc/ avec les autres).
- [ ] **Minifaders** (`minifaders2.html`) : `minifaders_selected.jpeg` (anciens numéros orange). Fait : `minifaders_window.png`.
- Une fois les nouvelles captures en place, retirer de `doc/` les anciennes images devenues inutiles (`synopt_buffer.jpeg`, `faders_fx_choice.jpeg`, `faders_direct_chan.jpeg`…) après vérification qu'aucune page ne les utilise.

## Devices — Control Fixtures (attributs GDTF)

- [ ] **Pan par le chemin le plus court (option, désactivée par défaut)** — demandé par Jacques (17/12). Le fondu de pan est linéaire en valeur DMX : une lyre 540° peut faire le grand tour alors que la même direction existe à ±360°. Il faut d'abord lire l'amplitude réelle du pan (PhysicalFrom/To de la fiche GDTF, non lue aujourd'hui), puis au fondu choisir parmi les valeurs équivalentes (±360°, dans la plage) la plus proche du départ. Contreparties : la valeur d'arrivée n'est plus celle de la mémoire et dépend du point de départ ; câbles/butées → option par appareil ou générale.
- [ ] **LTP faders, suites** : afficher dans Control Fixtures la valeur imposée par un fader ; paramètres des docks de type mémoire ; « Assert » à la Eos (ex. Shift+Flash : un fader monté reprend la main sans repasser par zéro) ; doc du LTP des faders ; lien fenêtre Color en mode DOCKS (étape 5).
- [ ] Ascenseur HORIZONTAL des rouleaux (device à >9 canaux : ne tiennent pas dans la fenêtre)
- [ ] Classer les attributs par CATÉGORIE GDTF (Feature : Position / Color / Beam / Gobo / Control…) — sections/onglets
- [ ] COLOR PICKER pour les attributs couleur (ColorAdd R/G/B/W, ColorSub C/M/Y) au lieu de rouleaux séparés
- [ ] Slots nommés (roue de gobo/couleur, prisme) : lire les ChannelFunction/ranges GDTF -> menu de slots
