#pragma once

#include "wc_fixture.h"   // [Fixtures] wc::Fixture + std::vector<wc::Fixture> wc_patch (source de verite du patch)

// [Fixtures] Régénère les tableaux legacy (Patch/output_fine/is_fine/curves/dimmer_type)
// depuis wc_patch (source de vérité) — appelé après toute édition/chargement du patch.
int rebuild_patch_from_fixtures();
// [Fixtures] Reconstruit wc_patch depuis les tableaux legacy courants (démarrage + chargement vieux show).
int synthesize_fixtures_from_legacy();
// [devices] Échafaudage : crée un device RGB de test (3 outputs base..base+2) sur un circuit, dans wc_patch.
int create_rgb_device_at(int base, int circuit);
// [devices] Échafaudage : crée un device en forme de MAC Aura (Shutter+Dimmer+Zoom+Pan16+Tilt16+RGBW) à
// l'adresse base, entièrement rattaché à UN circuit (1 device = 1 circuit). Le circuit porte l'intensité ;
// les autres attributs vivent dans output_devval[output]. Cf. docs/mac_aura_standard.md.
int create_mac_aura_at(int base, int circuit);
// [devices] Crée un device depuis un GDTF (description.xml extrait). Cf. gdtf_import.h.
int create_device_from_gdtf_at(const char* xmlpath, int mode_index, int base, int circuit);
// [Fixtures] Persistance texte du patch fixtures (dans le dossier du show).
int save_patch_fixtures_text(const char* file);
int load_patch_fixtures_text(const char* file);   // 0 = OK, 1 = absent (vieux show), 2 = format invalide

//////////////////PATCH//////////////////////////////////////////////////////////
extern int xpatch_window;
extern int ypatch_window;
extern int scroller_patch;
extern float Patch_Scroll_Factor;
extern int iddim;
extern bool index_affect_patch;
extern bool index_affect_patch_16bit;   // [2b] mode patch 16 bit
extern bool index_affect_patch_device;   // [devices] mode patch device RGB
extern bool index_menu_curve;
extern bool index_reset_curve;
extern bool index_square_curve;
extern bool index_fluo_curve;
extern bool index_preheat_curve;
extern bool Dimmers_selected[514];
extern int Patch[514];
extern bool dimmer_type[514];
extern unsigned short MergerArray[514];   // [2c-2A] 16 bit
extern int output_fine[514];   // [2b] patch 16 bit : output coarse -> son output fine
extern bool is_fine[514];       // [2b] output = LSB d'un canal 16 bit
extern unsigned char output_attribute[514];   // [devices] attribut GDTF de l'output (wc::AttrId) ; défaut Dimmer
extern unsigned short output_devdefault[514];  // [devices] valeur "home" (défaut GDTF) par output (bouton home)
extern unsigned short output_devval[514];      // [devices] valeur vivante 16 bit par output pour les attributs NON-Dimmer
                                               //           (Pan/Tilt/RGBW/Zoom/Shutter...) ; l'intensite reste dans MergerArray[circuit].
                                               //           = endpoint "plateau/live" du crossfade devices (analogue de bufferSaisie).
                                               //           Ecrit par l'editeur de la fenetre Control Fixtures + palettes.
extern short          circuit_device_fx[514];  // [devices] index wc_patch du device de ce circuit, -1 si aucun
extern bool           devval_frozen[514];     // [devices] attribut gele (par output coarse) : sortie = devval_freeze_val
extern unsigned short devval_freeze_val[514]; // [devices] valeur gelee 16 bit (capturee a la sortie du moment)
extern unsigned short devval_preset[514];
// [devices] Buffer d'attributs EDITE par Control Fixtures : la scene (output_devval) hors blind,
// la cue en preparation (devval_preset) en blind -- meme logique que bufferSaisie / bufferBlind.
unsigned short* devval_edit_buffer();
// Enregistre dans la memoire <mem> les attributs du buffer edite (scene ou blind) : tous, ou seulement
// ceux des appareils dont le circuit est selectionne (Modify).
void devval_record_all(int mem);
void devval_record_selected(int mem);
// [devices] Attributs "jamais regles" = valeurs HOME du patch (defaut GDTF : shutter ouvert, couleurs
// a fond, pan/tilt au centre...), pas 0 (0 = shutter ferme / couleur noire -> appareil eteint).
void devval_fill_default(int mem);                        // toute une memoire -> home
void devval_home_new_fixture(const wc::Fixture& fx);      // nouvel appareil : ses outputs -> home dans toutes les memoires + scene + preset      // [devices] endpoint "cue entrante" du crossfade (analogue de bufferBlind) ;
int  devval_repair_unset_fixtures();   // memoire ou TOUS les attributs d'un appareil valent 0 = jamais regle -> home (retourne le nb de reparations)
                                               //           rempli par refresh_mem_onpreset depuis Memoires_devval[preset].
                                               //           Le hot path interpole output_devval -> devval_preset via niveauX2.
extern char string_monitor_patch[1024];
extern bool index_patch_affect_is_done;
extern int last_dim_selected;
extern int dimmer_check_level;

// Curves splines
extern bool index_writing_curve;
extern float curve_spline_level;
extern int curve_selected;
extern int the_curve_spline_level[16];
extern int curve_report[16][256];
extern int index_curve_spline_level;
extern bool index_enable_curve_editing;
extern int curves[514];
extern int curve_ctrl_pt[16][8][2];
extern int diam_curve_node;
typedef struct curve_node {
int x, y;
fixed tangent;
} curve_node;
#define MAX_curve_nodeS 8
extern curve_node curve_nodes[MAX_curve_nodeS];
extern int curve_node_count;
extern fixed curve_curviness;
typedef struct NODE {
int x, y;
fixed tangent;
} NODE;
#define MAX_NODES 49
extern NODE nodes[MAX_NODES];
extern int node_count;
extern fixed curviness;
extern bool show_control_points;
extern int actual_step_node;
extern int next_step_node;
extern int numero_de_dock_goto_spline;

/////////////////LISTE PROJOS//////////////////////////
extern bool index_list_projecteurs;
extern bool index_edit_listproj;
extern char descriptif_projecteurs[514][25];
extern int Xlistproj;
extern int Ylistproj;
extern int line_list_is;
extern char listnum[12];
