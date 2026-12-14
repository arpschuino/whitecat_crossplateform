#pragma once

#include <string>

// [devices] Rendu et logique de la fenetre "Control Fixtures" (W_FIXTURECTL).
// fixturectl_window        : dessine la coquille (appele depuis graphics_rebuild1.cpp)
// do_logical_fixturectl    : gestion des clics/interactions (appele depuis procs_visuels_rebuild1.cpp)

int fixturectl_window(int xf, int yf);
int do_logical_fixturectl(int xf, int yf);

// [devices] Applique un delta (16 bit) a l'attribut <name> (nom GDTF ; "\x01" = Int) de tous les
// devices selectionnes. Appele par le drag (fixturectl_visu) et la molette (channels_core.cpp).
void fxc_apply_delta(const char* name, int delta);

// [devices] Menu de modes (dropdown) : true si un menu est ouvert. Le menu reste DANS la fenetre
// (qui s'agrandit automatiquement pour le loger), donc les clics sont captes normalement.
bool fxc_dropdown_open();
// Defile le menu ouvert a la molette (delta>0 = vers le haut). true si consomme (channels_core.cpp).
bool fxc_dropdown_wheel(int delta);

// [devices] Marque la molette <key> comme actionnee (drag OU molette souris) -> sa valeur s'affiche en
// info-bulle ~0,6 s. Appelee par channels_core.cpp au scroll.
void fxc_mark_turning(const char* key);

// [wizard] Attributs NON-Dimmer (clefs = noms GDTF, comme Control Fixtures) des devices dont le circuit est
// marque dans circ[1..512], dedupliques et regroupes par categorie. Retourne le nombre (<= maxn).
int fxc_attr_keys_for_circuits(const bool* circ, std::string* out, int maxn);
// [wizard] Output DMX (coarse) qui porte l'attribut <key> du device rattache a <circuit> ; 0 si aucun.
int fxc_attr_output_for_circuit(int circuit, const char* key);

// [color] Fenetre Color, cible DEVICES : applique une couleur RVB (0-255) aux attributs couleur des devices
// selectionnes (RGB direct, CMY = 255 - RVB, autres ColorAdd_* a 0). Retourne le nombre de devices modifies.
int fxc_apply_rgb_to_selected(int r, int g, int b);
// [color] Nombre de devices selectionnes ayant un attribut couleur pilotable.
int fxc_count_selected_color_devices();
// [color] Couleur RVB (0-255) du device selectionne (dernier clique, sinon le 1er) ; false si aucun device couleur.
bool fxc_selected_device_rgb(int* r, int* g, int* b);
