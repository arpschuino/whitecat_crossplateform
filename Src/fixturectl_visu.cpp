/*-------------------------------------------------------------------------------------------------------------
 White Cat - Control Fixtures window (devices)
 Copyright (C) 2009-2016 Christoph Guillermet - Maintenance 2026 Jacques Bouault (arpschuino.fr)
 GNU General Public License v2 or later. See <http://www.gnu.org/licenses/>.
---------------------------------------------------------------------------------------------------------------*/

/**
* \file fixturectl_visu.cpp
* \brief Fenetre "Control Fixtures" : contrôle des attributs des devices par ENCODEURS RELATIFS.
*
* Modele console : la commande agit sur TOUTE la selection (Selected_Channel[]) et par ATTRIBUT.
* Un rouleau (encodeur infini) par ATTRIBUT present dans la selection ; molette OU drag vertical =
* DELTA applique a chaque device selectionne (Pan de tous, Tilt de tous...) -> les ecarts entre
* lyres (fan) sont preserves. Ctrl = pas fin (1/65535), sinon pas grossier (1 DMX = 257).
*
* [devices] Les attributs sont identifies par leur NOM GDTF (ch.name : "Pan", "Gobo1", "Prism1"...),
* pas par un AttrId fige -> TOUT canal non-Dimmer est pilotable (gobo, prisme, roue, CTC, iris...).
* Le sentinelle "\x01" designe l'intensite (Int), traitee a part : delta sur bufferSaisie[circuit].
* Les autres attributs vivent dans output_devval[output] (endpoint live du crossfade LTP, cf. dmx_functions).
*
* Rouleaux REGROUPES par CATEGORIE (Intensity/Position/Color/Gobo/Beam/Framing/Control/Other) avec
* en-tetes + separateurs ; colonne de FILTRES a gauche (afficher/masquer par categorie) ; defilement
* horizontal FLUIDE (offset au pixel + clipping) ; fenetre redimensionnable (poignee coin bas-droit).
 **/

#include "wc_tus.h"
#include "gui_boutons_rebuild1.h"
#include "fixturectl_visu.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <algorithm>

// --- Geometrie des rouleaux (thumbwheels verticaux) : partagee rendu <-> logique ---
static const int FXC_ENC_X0 = 125;   // x du centre du 1er rouleau (scroll=0), relatif a xf (colonne de filtres a gauche)
static const int FXC_ENC_CY = 175;   // y du centre des rouleaux, relatif a yf (place les en-tetes de categorie au-dessus)
static const int FXC_ENC_DX = 68;    // pas horizontal de BASE (module par +/-3 selon la categorie)
static const int FXC_ROL_W  = 30;    // largeur d'un rouleau
static const int FXC_ROL_H  = 130;   // hauteur d'un rouleau
static const int FXC_MAXENC = 64;    // nb max de rouleaux (gros devices : Robin T.5 = ~39)
static const int FXC_GAP_SAME = 3;   // dans une meme categorie : rouleaux plus SERRES (pas = FXC_ENC_DX - FXC_GAP_SAME)
static const int FXC_GAP_CAT  = 18;  // entre deux categories : ecart NETTEMENT plus large (pas = FXC_ENC_DX + FXC_GAP_CAT)

// Colonne de boutons "filtres de categorie" a gauche (afficher/masquer par categorie).
static const int FXC_LEFT_X  = 8;    // x des boutons (relatif a xf)
static const int FXC_LEFT_W  = 74;   // largeur d'un bouton (le 1er rouleau demarre a FXC_ENC_X0 -> ~28px de marge)
static const int FXC_BTN_Y0  = 96;   // y du 1er bouton (relatif a yf)
static const int FXC_BTN_H   = 18;   // hauteur d'un bouton
static const int FXC_BTN_GAP = 4;    // espace vertical entre boutons

// Sentinelle "intensite" (Int) : un octet 0x01, jamais un nom d'attribut GDTF.
static const char FXC_INT[] = "\x01";
static inline bool fxc_is_int(const std::string& key){ return key.size()==1 && (unsigned char)key[0]==0x01; }

// Libelle court d'un attribut (mappe les noms GDTF connus vers un libelle compact, sinon nom brut).
static std::string fxc_label(const std::string& key)
{
    if(fxc_is_int(key))     return "Int";
    if(key=="ColorAdd_R")   return "R";
    if(key=="ColorAdd_G")   return "G";
    if(key=="ColorAdd_B")   return "B";
    if(key=="ColorAdd_W")   return "W";
    if(key=="ColorSub_C")   return "C";
    if(key=="ColorSub_M")   return "M";
    if(key=="ColorSub_Y")   return "Y";
    if(key=="Shutter1")     return "Shut";
    return key;   // nom GDTF tel quel (tronque au dessin s'il est trop long)
}

// Libelle ajuste a la largeur d'un rouleau : tronque avec "…" si trop long. true si tronque.
static bool fxc_fit_label(const std::string& key, std::string& out)
{
    out = fxc_label(key);
    if(petitchiffre.TextWidth(out.c_str()) <= FXC_ENC_DX-4) return false;
    const char* ell = "\xE2\x80\xA6";
    while(!out.empty()){
        out.pop_back();
        std::string cand = out + ell;
        if(petitchiffre.TextWidth(cand.c_str()) <= FXC_ENC_DX-4){ out = cand; return true; }
    }
    out = ell; return true;
}

// Un circuit est-il un device selectionne ? (selectionne ET porte au moins un channel)
static inline bool fxc_circuit_selected_device(int circuit)
{
    return circuit>0 && circuit<514 && Selected_Channel[circuit]==1;
}

// Nom canonique GDTF d'un AttrId mappe ("" si non mappe) : fallback pour les devices charges d'un
// ancien show (fichier <= v3, sans ch.name) mais dont l'AttrId est connu.
static const char* fxc_attr_canonical(uint8_t a)
{
    switch(a){
        case wc::ATTR_PAN:        return "Pan";
        case wc::ATTR_TILT:       return "Tilt";
        case wc::ATTR_ZOOM:       return "Zoom";
        case wc::ATTR_SHUTTER1:   return "Shutter1";
        case wc::ATTR_COLORADD_R: return "ColorAdd_R";
        case wc::ATTR_COLORADD_G: return "ColorAdd_G";
        case wc::ATTR_COLORADD_B: return "ColorAdd_B";
        case wc::ATTR_COLORADD_W: return "ColorAdd_W";
    }
    return "";
}

// Clef d'un channel non-Dimmer = son nom GDTF ; a defaut, le nom canonique de son AttrId ; sinon "?".
static inline std::string fxc_chan_key(const wc::Channel& ch)
{
    if(ch.name[0]) return std::string(ch.name);
    const char* cn = fxc_attr_canonical(ch.attribute);
    return cn[0] ? std::string(cn) : std::string("?");
}

// --- Categories d'attributs (regroupement + filtres) ---
enum { FXC_CAT_INT=0, FXC_CAT_POS, FXC_CAT_COLOR, FXC_CAT_GOBO, FXC_CAT_BEAM, FXC_CAT_FRAMING, FXC_CAT_CONTROL, FXC_CAT_OTHER, FXC_CAT_N };
static bool g_fxc_cat_hidden[FXC_CAT_N] = {false};   // filtres afficher/masquer

static bool ci_contains(const std::string& hay, const char* needle)
{
    std::string h=hay, n=needle;
    for(size_t i=0;i<h.size();++i) h[i]=(char)tolower((unsigned char)h[i]);
    for(size_t i=0;i<n.size();++i) n[i]=(char)tolower((unsigned char)n[i]);
    return h.find(n)!=std::string::npos;
}

// Categorie d'un attribut d'apres son nom GDTF (ordre des tests = priorite).
static int fxc_category(const std::string& key)
{
    if(fxc_is_int(key)) return FXC_CAT_INT;
    if(ci_contains(key,"pan")||ci_contains(key,"tilt")||ci_contains(key,"position")) return FXC_CAT_POS;
    if(ci_contains(key,"color")||ci_contains(key,"colour")||ci_contains(key,"cto")||ci_contains(key,"ctc")||ci_contains(key,"ctb")
       ||ci_contains(key,"tint")||ci_contains(key,"cri")||ci_contains(key,"hue")||ci_contains(key,"saturation")) return FXC_CAT_COLOR;  // "colour" = repli orthographe britannique
    if(ci_contains(key,"gobo")||ci_contains(key,"animation")) return FXC_CAT_GOBO;
    if(ci_contains(key,"blade")||ci_contains(key,"shaper")||ci_contains(key,"fram")||ci_contains(key,"knife")) return FXC_CAT_FRAMING;
    if(ci_contains(key,"zoom")||ci_contains(key,"focus")||ci_contains(key,"iris")||ci_contains(key,"frost")
       ||ci_contains(key,"prism")||ci_contains(key,"shutter")||ci_contains(key,"strobe")||ci_contains(key,"beam")) return FXC_CAT_BEAM;
    if(ci_contains(key,"control")||ci_contains(key,"function")||ci_contains(key,"led")||ci_contains(key,"macro")
       ||ci_contains(key,"reset")||ci_contains(key,"lamp")||ci_contains(key,"fan")||ci_contains(key,"speed")) return FXC_CAT_CONTROL;
    return FXC_CAT_OTHER;
}
static const char* fxc_category_name(int c)
{
    switch(c){
        case FXC_CAT_INT:     return "Intensity";
        case FXC_CAT_POS:     return "Position";
        case FXC_CAT_COLOR:   return "Color";
        case FXC_CAT_GOBO:    return "Gobo";
        case FXC_CAT_BEAM:    return "Beam";
        case FXC_CAT_FRAMING: return "Framing";
        case FXC_CAT_CONTROL: return "Control";
    }
    return "Other";
}

// Liste ordonnee des categories PRESENTES dans la selection (filtres ignores). Retourne le nombre.
static int fxc_present_cats(int* out)
{
    bool pres[FXC_CAT_N]; for(int c=0;c<FXC_CAT_N;c++) pres[c]=false;
    for(int c=1;c<514;c++) if(Selected_Channel[c]==1){ pres[FXC_CAT_INT]=true; break; }
    for(size_t f=0;f<wc_patch.size();f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            pres[fxc_category(fxc_chan_key(ch))]=true;
        }
    }
    int n=0; for(int c=0;c<FXC_CAT_N;c++) if(pres[c]) out[n++]=c;
    return n;
}

// Liste des attributs (clefs) presents dans la selection : Int d'abord (si un circuit selectionne),
// puis les noms d'attributs NON-Dimmer des devices selectionnes, dedupliques, puis REGROUPES par
// categorie (stable : ordre DMX conserve dans chaque groupe). Retourne le nombre (<= maxn).
static int fxc_build_display(std::string* out, int maxn)
{
    int n=0;
    if(!g_fxc_cat_hidden[FXC_CAT_INT])
        for(int c=1;c<514 && n<maxn;c++) if(Selected_Channel[c]==1){ out[n++]=FXC_INT; break; }
    for(size_t f=0; f<wc_patch.size() && n<maxn; f++)
    {
        if(wc_patch[f].channels.empty()) continue;
        int circ = (int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size() && n<maxn;c++)
        {
            const wc::Channel& ch = wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;      // l'intensite est portee par Int
            std::string key = fxc_chan_key(ch);
            if(g_fxc_cat_hidden[fxc_category(key)]) continue;   // categorie masquee (filtre gauche)
            bool seen=false; for(int k=0;k<n;k++) if(out[k]==key){ seen=true; break; }
            if(!seen) out[n++]=key;
        }
    }
    std::stable_sort(out, out+n, [](const std::string& a, const std::string& b){ return fxc_category(a) < fxc_category(b); });
    return n;
}

// Valeur affichee d'un attribut + drapeau "mixte" (plusieurs devices selectionnes aux valeurs
// differentes -> le nombre n'a plus de sens, on affichera "..."). Pour Int : bufferSaisie[circuit].
static void fxc_value_and_mixed(const std::string& key, int& val, bool& mixed, bool stage=false, bool scene_only=false)
{
    mixed=false; int first=-1;
    if(fxc_is_int(key)){
        unsigned short* ib = stage ? bufferSequenciel : ((index_blind==1)?bufferBlind:bufferSaisie);   // [blind] cue en preparation ; stage = niveau en scene (comme l espace circuits)
        for(int c=1;c<514;c++) if(Selected_Channel[c]==1){ int v=(int)ib[c]; if(first<0)first=v; else if(v!=first) mixed=true; }
        val = first<0?0:first; return;
    }
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            int v= scene_only ? (int)ltp_scene_devval(ch.coarse_addr)                           // [LTP faders] scene seule (bleu)
                 : (stage || index_blind!=1) ? (int)ltp_effective_devval(ch.coarse_addr)   // [LTP faders] valeur reellement envoyee
                                            : (int)devval_edit_buffer()[ch.coarse_addr];   // [blind] cue en preparation
            if(first<0)first=v; else if(v!=first) mixed=true;
            break;
        }
    }
    val = first<0?0:first;
}

// --- Slots nommes (parametres a crans : gobo, roue de couleur, prisme, modes...) ---

// Canal de reference pour <key> (dernier device selectionne en priorite, sinon le 1er). NULL si aucun.
static const wc::Channel* fxc_ref_channel(const std::string& key)
{
    const wc::Channel* fallback=nullptr;
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            if(circ==last_ch_selected) return &ch;   // priorite au dernier selectionne
            if(!fallback) fallback=&ch;
            break;
        }
    }
    return fallback;
}
// [devices] Affichage "physique" facon EOS = aussi le signal "PROPORTIONNEL". true si l'attribut a une
// plage physique parlante (Angle, Hz, K°, ou None NON normalise comme CRI 80..90). Percent/ColorComponent
// et plage normalisee 0..1 (0..100) -> level. Donnee dispo a l'import ET au chargement (patch v7).
static bool fxc_show_physical(const wc::Channel* ch)
{
    if(!ch) return false;
    if(ch->phys_from == ch->phys_to) return false;                // pas de plage -> level
    switch(ch->phys_unit){
        case wc::PU_PERCENT:
        case wc::PU_COLORCOMPONENT: return false;                 // = level (suit dmx_view)
        case wc::PU_NONE: {                                        // None : physique si plage non normalisee
            float lo=ch->phys_from, hi=ch->phys_to; if(lo>hi){ float t=lo; lo=hi; hi=t; }
            bool n01 =(lo>-0.001f&&lo<0.001f&&hi>0.999f&&hi<1.001f);
            bool n100=(lo>-0.1f  &&lo<0.1f  &&hi>99.9f &&hi<100.1f);
            return !(n01 || n100);
        }
        default: return true;                                     // unite dimensionnelle -> physique
    }
}

// Nb de tranches STEP (non proportionnelles) d'un canal (modele "par tranches", patch v8+).
static int fxc_step_ranges(const wc::Channel* ch){
    int n=0; if(ch) for(size_t i=0;i<ch->ranges.size();++i) if(!ch->ranges[i].proportional) n++;
    return n;
}
// "slotted" = on AJOUTE un menu de modes sous la molette (modele EOS "molette + menu").
// Modele PAR TRANCHES (v8+) : slotted <=> le canal a au moins une tranche STEP (et des reperes a lister).
//   -> que du proportionnel (Pan, CRI, CTO, vitesse gobo, RGB...) = molette seule ;
//   -> tranches step (gobos, couleurs, macros, pulses...) = menu ; mixte (Iris, Shutter, Gobo) = molette + menu.
// Repli (patch < v8, sans tranches) : ancienne heuristique phys_hint / nombre de crans.
static const size_t FXC_SLOT_MIN = 6;
static inline bool fxc_is_slotted(const wc::Channel* ch){
    if(!ch) return false;
    if(!ch->ranges.empty()) return fxc_step_ranges(ch) > 0 && !ch->slots.empty();
    if(fxc_show_physical(ch))                return false;   // (legacy) plage physique reelle = molette
    if(ch->phys_hint == wc::PHYS_CONTINUOUS) return false;
    if(ch->phys_hint == wc::PHYS_MODE)       return ch->slots.size() >= 2;
    return ch->slots.size() >= FXC_SLOT_MIN;
}

// Index du slot contenant la valeur 16 bit <val> (le plus grand from16 <= val), -1 si aucun.
static int fxc_slot_index(const wc::Channel* ch, int val)
{
    if(!ch) return -1;
    int idx=-1;
    for(size_t i=0;i<ch->slots.size();i++){ if((int)ch->slots[i].from16 <= val) idx=(int)i; else break; }
    return idx;
}

// Saute au slot precedent/suivant (dir = -1/+1) sur CHAQUE device selectionne, chacun dans SA table.
static void fxc_step_slot(const std::string& key, int dir)
{
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            if(ch.slots.size()>=2){
                int o=(int)ch.coarse_addr;
                if(o>0 && o<514){
                    int idx=fxc_slot_index(&ch,(int)(index_blind==1 ? devval_edit_buffer()[o] : ltp_effective_devval(o))); if(idx<0) idx=0;
                    idx+=dir; if(idx<0)idx=0; if(idx>=(int)ch.slots.size())idx=(int)ch.slots.size()-1;
                    if(!hipass_write_devval(o,ch.slots[idx].from16)) devval_edit_buffer()[o]=ch.slots[idx].from16;
                }
            }
            break;
        }
    }
}

// Va DIRECTEMENT au slot d'index <idx> (clic sur un bouton de mode) sur chaque device selectionne.
static void fxc_set_slot(const std::string& key, int idx)
{
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            if(!ch.slots.empty()){
                int o=(int)ch.coarse_addr;
                if(o>0 && o<514){
                    int i2=idx; if(i2<0)i2=0; if(i2>=(int)ch.slots.size())i2=(int)ch.slots.size()-1;
                    if(!hipass_write_devval(o,ch.slots[i2].from16)) devval_edit_buffer()[o]=ch.slots[i2].from16;
                }
            }
            break;
        }
    }
}

// Affichage "boutons empiles" (tous les modes visibles) plutot que molette+bouton :
// reserve aux canaux a PEU de modes (les grosses roues -> menu deroulant, chantier suivant).
static const size_t FXC_BTNLIST_MAX = 6;
static inline bool fxc_is_buttonlist(const wc::Channel* ch){
    // boutons-SEULS uniquement pour un canal PUR step (aucune tranche proportionnelle) et peu de modes.
    // Un hybride (au moins une tranche proportionnelle) garde toujours sa molette -> molette + menu.
    if(!fxc_is_slotted(ch)) return false;
    if(!ch->ranges.empty()){ for(size_t i=0;i<ch->ranges.size();++i) if(ch->ranges[i].proportional) return false; }
    return ch->slots.size() <= FXC_BTNLIST_MAX;
}

// Applique un DELTA (16 bit) a l'attribut <key> de TOUS les devices selectionnes.
// Preserve les ecarts entre lyres (chaque valeur += meme delta, clampee).
void fxc_apply_delta(const char* name, int delta)
{
    if(delta==0 || !name) return;
    std::string key(name);
    if(fxc_is_int(key))   // level : applique a TOUS les circuits selectionnes (classiques + devices)
    {
        for(int c=1;c<514;c++)
            if(Selected_Channel[c]==1){ unsigned short* ib=(index_blind==1)?bufferBlind:bufferSaisie; int v=(int)ib[c]+delta; if(v<0)v=0; if(v>65535)v=65535; ib[c]=(unsigned short)v; }
        return;
    }
    for(size_t f=0; f<wc_patch.size(); f++)
    {
        if(wc_patch[f].channels.empty()) continue;
        int circ = (int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++)
        {
            const wc::Channel& ch = wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            int o=(int)ch.coarse_addr;
            if(o>0 && o<514){ unsigned short* b=devval_edit_buffer(); int v=(int)(index_blind==1 ? b[o] : ltp_effective_devval(o))+delta; if(v<0)v=0; if(v>65535)v=65535;
                if(!hipass_write_devval(o,v)) b[o]=(unsigned short)v; }   // [LTP faders] part de la valeur affichee ; [hipass] -> dans le fader
            break; // 1 channel de cet attribut par device
        }
    }
}

// [color] Couleur RVB (0-255) de la fenetre Color -> attributs couleur des devices selectionnes.
// Additif (ColorAdd_R/G/B, ColorRGB_Red/Green/Blue) : direct ; soustractif (ColorSub_C/M/Y) : 255 - composante ;
// autres emetteurs additifs (ColorAdd_W, _A, _RY...) : 0, pour ne pas delaver la teinte. Le reste (roue, CTO,
// macros) n'est pas touche, ni l'intensite. Blind respecte (devval_edit_buffer) ; un attribut gele (Freeze)
// garde sa valeur de gel. Retourne le nombre de devices modifies.
int fxc_apply_rgb_to_selected(int r, int g, int b)
{
    int n=0;
    unsigned short* buf=devval_edit_buffer();
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        bool any=false;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            std::string k=fxc_chan_key(ch);
            int v=-1;
            if(k=="ColorAdd_R"||k=="ColorRGB_Red")        v=r;
            else if(k=="ColorAdd_G"||k=="ColorRGB_Green") v=g;
            else if(k=="ColorAdd_B"||k=="ColorRGB_Blue")  v=b;
            else if(k=="ColorSub_C") v=255-r;
            else if(k=="ColorSub_M") v=255-g;
            else if(k=="ColorSub_Y") v=255-b;
            else if(k.compare(0,9,"ColorAdd_")==0) v=0;
            if(v<0) continue;
            int o=(int)ch.coarse_addr;
            if(o>0 && o<514){ if(!hipass_write_devval(o,wc::dmx8_to_lvl(v))) buf[o]=wc::dmx8_to_lvl(v); any=true; }
        }
        if(any) n++;
    }
    return n;
}

// [color] Couleur RVB (0-255) du device selectionne (dernier clique, sinon le 1er de la selection), lue dans ses
// attributs couleur (RGB directs, CMY inverses) dans le buffer edite (scene, ou preset en Blind). false si aucun.
bool fxc_selected_device_rgb(int* r, int* g, int* b)
{
    unsigned short* buf=devval_edit_buffer();
    int pass_first = -1;
    for(int pass=0; pass<2; pass++)   // passe 0 : le dernier circuit clique ; passe 1 : le premier device selectionne
    {
        for(size_t f=0; f<wc_patch.size(); f++){
            if(wc_patch[f].channels.empty()) continue;
            int circ=(int)wc_patch[f].channels[0].circuit;
            if(!fxc_circuit_selected_device(circ)) continue;
            if(pass==0 && circ!=last_ch_selected) continue;
            int rgb[3]={-1,-1,-1};
            for(size_t c=0;c<wc_patch[f].channels.size();c++){
                const wc::Channel& ch=wc_patch[f].channels[c];
                int o=(int)ch.coarse_addr; if(o<1 || o>513) continue;
                std::string k=fxc_chan_key(ch);
                int v=(int)wc::lvl_to_dmx8(buf[o]);
                if(k=="ColorAdd_R"||k=="ColorRGB_Red")        rgb[0]=v;
                else if(k=="ColorAdd_G"||k=="ColorRGB_Green") rgb[1]=v;
                else if(k=="ColorAdd_B"||k=="ColorRGB_Blue")  rgb[2]=v;
                else if(k=="ColorSub_C") rgb[0]=255-v;
                else if(k=="ColorSub_M") rgb[1]=255-v;
                else if(k=="ColorSub_Y") rgb[2]=255-v;
            }
            if(rgb[0]>=0 && rgb[1]>=0 && rgb[2]>=0){ *r=rgb[0]; *g=rgb[1]; *b=rgb[2]; return true; }
        }
        (void)pass_first;
    }
    return false;
}

// [color] Nombre de devices selectionnes portant au moins un attribut couleur pilotable par la fenetre Color.
int fxc_count_selected_color_devices()
{
    int n=0;
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            std::string k=fxc_chan_key(wc_patch[f].channels[c]);
            if(k.compare(0,9,"ColorAdd_")==0 || k.compare(0,9,"ColorSub_")==0 || k.compare(0,9,"ColorRGB_")==0){ n++; break; }
        }
    }
    return n;
}

// Remet l'attribut <key> a sa valeur "home" (defaut GDTF) sur tous les devices selectionnes.
// Int (Dimmer) : home = 0 (intensite eteinte).
static void fxc_apply_home(const std::string& key)
{
    if(fxc_is_int(key)){
        for(int c=1;c<514;c++) if(Selected_Channel[c]==1){ if(index_blind==1) bufferBlind[c]=0; else bufferSaisie[c]=0; }
        return;
    }
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch = wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(fxc_chan_key(ch)!=key) continue;
            int o=(int)ch.coarse_addr;
            if(o>0&&o<514){ if(!hipass_write_devval(o,output_devdefault[o])) devval_edit_buffer()[o]=output_devdefault[o]; }
            break;
        }
    }
}

// [wizard] Attributs des devices dont le circuit est marque dans circ[] (Wizard CH : wizard_buffer_in).
int fxc_attr_keys_for_circuits(const bool* circ, std::string* out, int maxn)
{
    std::vector<std::string> keys;
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circuit=(int)wc_patch[f].channels[0].circuit;
        if(circuit<1 || circuit>512 || !circ[circuit]) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER || ch.attribute==wc::ATTR_RAW) continue;
            std::string k=fxc_chan_key(ch);
            if(std::find(keys.begin(),keys.end(),k)==keys.end()) keys.push_back(k);
        }
    }
    std::stable_sort(keys.begin(),keys.end(),[](const std::string& a,const std::string& b){ return fxc_category(a)<fxc_category(b); });
    int n=0;
    for(size_t i=0;i<keys.size() && n<maxn;i++) out[n++]=keys[i];
    return n;
}

// [wizard] Output (coarse) portant l'attribut <key> du device rattache a <circuit> ; 0 si aucun.
int fxc_attr_output_for_circuit(int circuit, const char* key)
{
    if(!key || !key[0]) return 0;
    std::string k(key);
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty() || (int)wc_patch[f].channels[0].circuit!=circuit) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER || ch.attribute==wc::ATTR_RAW) continue;
            if(fxc_chan_key(ch)!=k) continue;
            int o=(int)ch.coarse_addr;
            return (o>0 && o<514) ? o : 0;
        }
    }
    return 0;
}

// [devices] Freeze d'attribut : etat sur les devices selectionnes -> 0 aucun gele, 1 certains, 2 tous.
// Int : Freeze des circuits (freeze_levels) sur les circuits selectionnes.
static int fxc_freeze_state(const std::string& key)
{
    int n=0, nf=0;
    if(fxc_is_int(key)){
        for(int c=1;c<513;c++) if(Selected_Channel[c]==1){ n++; if(freeze_levels.count(c)) nf++; }
    } else {
        for(size_t f=0; f<wc_patch.size(); f++){
            if(wc_patch[f].channels.empty()) continue;
            int circ=(int)wc_patch[f].channels[0].circuit;
            if(!fxc_circuit_selected_device(circ)) continue;
            for(size_t c=0;c<wc_patch[f].channels.size();c++){
                const wc::Channel& ch=wc_patch[f].channels[c];
                if(ch.attribute==wc::ATTR_DIMMER || fxc_chan_key(ch)!=key) continue;
                int o=(int)ch.coarse_addr;
                if(o>0&&o<514){ n++; if(devval_frozen[o]) nf++; }
                break;
            }
        }
    }
    if(nf==0) return 0;
    return (nf==n) ? 2 : 1;
}

// Bascule le Freeze de l'attribut <key> sur les devices selectionnes : tous geles -> degel ; sinon gel
// de ceux qui ne le sont pas, a la valeur de SORTIE du moment (fondu en cours compris).
// Au degel, la valeur gelee devient la valeur live (output_devval) : pas de saut.
static void fxc_apply_freeze(const std::string& key)
{
    bool unfreeze = (fxc_freeze_state(key)==2);
    if(fxc_is_int(key)){
        for(int c=1;c<513;c++) if(Selected_Channel[c]==1) set_channel_freeze(c, !unfreeze);
        return;
    }
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        int circ=(int)wc_patch[f].channels[0].circuit;
        if(!fxc_circuit_selected_device(circ)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER || fxc_chan_key(ch)!=key) continue;
            int o=(int)ch.coarse_addr;
            if(o>0&&o<514){
                if(unfreeze){
                    if(devval_frozen[o]){ output_devval[o]=devval_freeze_val[o]; devval_frozen[o]=0; }
                } else if(!devval_frozen[o]){
                    int from=output_devval[o], to=devval_preset[o];   // meme calcul que la sortie (dmx_functions)
                    int v=from+(int)((long long)(to-from)*niveauX2/wc::LVL_MAX);
                    if(v<0)v=0; if(v>65535)v=65535;
                    devval_freeze_val[o]=(unsigned short)v;
                    devval_frozen[o]=1;
                }
            }
            break;
        }
    }
}

// ============================================================================
// Layout horizontal + defilement FLUIDE au pixel.
//   cx_rel[i] = decalage du centre du rouleau i par rapport au centre du 1er (cx_rel[0]=0).
//   ecart = FXC_ENC_DX +FXC_GAP entre deux categories, -FXC_GAP dans une meme categorie.
//   screen center = xf + FXC_ENC_X0 + cx_rel[i] - g_fxc_scroll_px.
// ============================================================================
static int g_fxc_scroll_px = 0;   // offset de defilement, en pixels
static std::string g_fxc_turning;         // [devices] molette en cours de manipulation -> info-bulle de valeur
static Uint32      g_fxc_turning_ms = 0;  // horodatage du dernier mouvement (info-bulle affichee ~0,6 s apres)
// [devices] marque la molette <key> comme actionnee (drag OU molette souris) -> affiche sa valeur en info-bulle
void fxc_mark_turning(const char* key){ g_fxc_turning = key ? key : ""; g_fxc_turning_ms = SDL_GetTicks(); }
static std::string g_fxc_drop_key;    // [devices] canal dont le menu de modes (dropdown) est ouvert ("" = aucun)
static int         g_fxc_drop_scroll = 0;   // 1er mode visible dans le menu
static int         g_fxc_drop_saved_h = 0;  // hauteur fenetre avant agrandissement auto (0 = pas agrandie)
static const int   FXC_DROP_MAXVIS = 14;    // nb max de modes visibles (la fenetre s'agrandit pour les loger)
static void fxc_close_dropdown();           // ferme le menu + restaure la hauteur (defini plus bas)

static void fxc_layout(const std::string* disp, int n, int* cx_rel, int& content_w)
{
    int prev_cat=-1, x=0;
    for(int i=0;i<n;i++){
        int cat = fxc_category(disp[i]);
        if(i>0) x += (cat!=prev_cat) ? (FXC_ENC_DX + FXC_GAP_CAT) : (FXC_ENC_DX - FXC_GAP_SAME);
        cx_rel[i]=x; prev_cat=cat;
    }
    // On reserve FXC_ENC_DX (largeur de l'ETIQUETTE, 68px) et non FXC_ROL_W (rouleau, 30px) : sinon
    // l'etiquette du dernier circuit debordait du clip au defilement max. Laisse ~16px d'air a droite.
    content_w = (n>0) ? (x + FXC_ENC_DX) : 0;
}
static inline int fxc_view_left (int xf){ return xf + FXC_ENC_X0 - 18; }   // -18 : loge le bouton home (32 de large) sans rognage
static inline int fxc_view_right(int xf){ return xf + fixturectl_window_w - 6; }   // -6 (et non -12) : le dernier rouleau debordait de ~3px du clip
static inline int fxc_view_w    (int xf){ return fxc_view_right(xf) - fxc_view_left(xf); }
static inline int fxc_scx(int xf, int i, const int* cx_rel){ return xf + FXC_ENC_X0 + cx_rel[i] - g_fxc_scroll_px; }
static void fxc_clamp_scroll(int content_w, int xf){ int m=content_w - fxc_view_w(xf); if(m<0)m=0; if(g_fxc_scroll_px>m)g_fxc_scroll_px=m; if(g_fxc_scroll_px<0)g_fxc_scroll_px=0; }

// Geometrie de la barre (pixel) ; renvoie true si un ascenseur est necessaire.
static bool fxc_scrollbar_geom(int xf, int yf, int content_w, int& x0, int& sbY, int& trackw, int& thumbx, int& thumbw)
{
    x0     = xf + FXC_ENC_X0 - 15;
    sbY    = yf + fixturectl_window_h - 28;
    trackw = (xf + fixturectl_window_w - 25) - x0;
    int vw = fxc_view_w(xf);
    if(content_w<=vw){ thumbw=trackw; thumbx=x0; return false; }
    thumbw = (int)((long)trackw*vw/content_w); if(thumbw<20) thumbw=20;
    int maxs = content_w - vw;
    thumbx = x0 + (int)((long)(trackw-thumbw)*g_fxc_scroll_px/maxs);
    return true;
}

// Attribut (clef) de l'encodeur VISIBLE situe sous (px,py), ou "" si aucun.
static std::string fxc_attr_at_point(int xf, int yf, int px, int py)
{
    std::string disp[FXC_MAXENC]; int n = fxc_build_display(disp, FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w); fxc_clamp_scroll(content_w, xf);
    int cy = yf + FXC_ENC_CY, VL = fxc_view_left(xf), VR = fxc_view_right(xf);
    for(int i=0;i<n;i++){
        int scx = fxc_scx(xf, i, cx_rel);
        if(scx+FXC_ROL_W/2 < VL || scx-FXC_ROL_W/2 > VR) continue;   // hors viewport
        if(px>scx-FXC_ROL_W/2 && px<scx+FXC_ROL_W/2 && py>cy-FXC_ROL_H/2 && py<cy+FXC_ROL_H/2) return disp[i];
    }
    return std::string();
}

static const char* fxc_unit_suffix(uint8_t u)
{
    switch(u){
        case wc::PU_ANGLE:        return "\xC2\xB0";              // degre
        case wc::PU_ANGULARSPEED: return "\xC2\xB0/s";
        case wc::PU_FREQUENCY:    return "Hz";
        case wc::PU_TIME:         return "s";
        case wc::PU_LENGTH:       return "m";
        case wc::PU_TEMPERATURE:  return "K";
        case wc::PU_SPEED:        return "m/s";
        default:                  return "";
    }
}
// Texte de la valeur d'un rouleau : physique (avec unite) si "il y a lieu", sinon dmx_view (%/DMX).
static std::string fxc_value_text(const std::string& key, int refval, bool mixed)
{
    if(mixed) return "\xE2\x80\xA6";
    const wc::Channel* ch = fxc_ref_channel(key);
    if(fxc_show_physical(ch)){
        float phys = ch->phys_from + (refval/65535.0f)*(ch->phys_to - ch->phys_from);
        float av = phys<0?-phys:phys;
        char buf[32];
        snprintf(buf,sizeof buf, av>=100.0f?"%.0f%s":"%.1f%s", phys, fxc_unit_suffix(ch->phys_unit));
        return buf;
    }
    int d8 = (int)(refval >> 8);                                  // level : octet fort
    return ol::ToString(dmx_view ? d8 : (int)(d8/2.55));          // dmx_view : 1 = DMX 0..255, 0 = % 0..100
}

// Dessine un rouleau vertical (thumbwheel) : corps + crans defilants + repere + textes (centres).
// Convention "fonction en haut" (coherente avec les rouleaux simples) :
//   HAUT = nom d'attribut (fonction) pour TOUS les rouleaux.
//   BAS  = valeur DMX (continu) OU declencheur du menu de modes " nom v " (slotted).
// slotted (canal a modes) = facon EOS : la molette reste (plage continue) ET un declencheur de menu
// en bas. mixed = plusieurs devices aux valeurs differentes -> "..." au lieu du nombre/mode.
// [blind] deux valeurs empilees sous la molette (scene / preset) : la rangee home + F descend d'une ligne
// [LTP faders] Intensite des circuits selectionnes venant des faders (bufferFaders) : any = au moins un > 0.
static void fxc_int_fader_value(int& val, bool& mixed, bool& any)
{
    any=false; mixed=false; int first=-1;
    for(int c=1;c<514;c++) if(Selected_Channel[c]==1){
        int v=(int)bufferFaders[c]; if(v>0) any=true;
        if(first<0)first=v; else if(v!=first) mixed=true;
    }
    val = first<0?0:first;
}
static bool fxc_key_by_fader(const std::string& key);
// Une 2e ligne de valeurs est affichee (blind : preset ; sinon : valeur issue des faders) -> on decale
// d'autant les boutons home / F et la suite.
static bool fxc_any_by_fader()
{
    int v; bool m, any; fxc_int_fader_value(v, m, any);
    if(any) return true;
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        if(!fxc_circuit_selected_device((int)wc_patch[f].channels[0].circuit)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER) continue;
            if(ltp_owner_of((int)ch.coarse_addr)>=0) return true;
        }
    }
    return false;
}
static inline int fxc_blind_dy(){ return (index_blind==1 || fxc_any_by_fader()) ? 12 : 0; }

// [LTP faders] un parametre de devices selectionnes est-il impose par un fader (valeur en orange) ?
static bool fxc_key_by_fader(const std::string& key)
{
    if(fxc_is_int(key)){ int v; bool m, any; fxc_int_fader_value(v, m, any); return any; }
    for(size_t f=0; f<wc_patch.size(); f++){
        if(wc_patch[f].channels.empty()) continue;
        if(!fxc_circuit_selected_device((int)wc_patch[f].channels[0].circuit)) continue;
        for(size_t c=0;c<wc_patch[f].channels.size();c++){
            const wc::Channel& ch=wc_patch[f].channels[c];
            if(ch.attribute==wc::ATTR_DIMMER || fxc_chan_key(ch)!=key) continue;
            if(ltp_owner_of((int)ch.coarse_addr)>=0) return true;
            break;
        }
    }
    return false;
}

static void fxc_draw_encoder(int cx, int cy, const std::string& key, int refval, bool mixed, bool hovered,
                             bool slotted, const std::string& slotName,
                             bool show_stage=false, int stageval=0, bool stagemixed=false)
{
    int w = FXC_ROL_W, h = FXC_ROL_H;
    int left = cx - w/2, top = cy - h/2;

    Rect Body(Vec2D(left, top), Vec2D(w, h));
    Body.SetRoundness(3);
    Body.SetLineWidth(epaisseur_ligne_fader);
    Body.Draw(CouleurGrisAnthracite);

    int halfh = h/2;
    float peak = 0.55f;
    for(int y=1; y<h-1; y++)
    {
        int dy = y-halfh; if(dy<0) dy=-dy;
        float a = 1.0f - (float)dy/(float)halfh;
        if(a<0) a=0;
        Line(Vec2D(left+1, top+y), Vec2D(left+w-1, top+y)).Draw(CouleurGrisClair.WithAlpha(a*a*a*peak));
    }
    Body.DrawOutline(hovered ? Rgba(1,1,1) : CouleurGrisClair);

    // crans projetes sur un CYLINDRE (tambour) : la position verticale suit sin(angle) -> les crans se
    // resserrent et s'attenuent vers les bords, s'ecartent et se detachent au centre ; la phase tourne avec
    // la valeur -> illusion d'une vraie molette qui roule.
    {
        const int   N = 7;                                   // nb de crans sur un demi-tour visible
        const float R = (float)(h/2 - 2);
        float phase = ((float)(refval >> 8) / 255.0f) * 6.2831853f;   // 1 tour complet sur la plage
        for(int i=0;i<2*N;i++){
            float th = phase + (float)i * (3.14159265f / N);
            float c  = cosf(th);
            if(c <= 0.06f) continue;                         // face arriere du cylindre : cachee
            int yy = cy - (int)(R * sinf(th));
            Line(Vec2D(left+3, yy), Vec2D(left+w-3, yy)).Draw(CouleurGrisClair.WithAlpha(c*c*0.85f));
        }
    }

    Line(Vec2D(left, cy), Vec2D(left+w-1, cy)).Draw(CouleurFader);   // repere de lecture central

    // HAUT : libelle d'attribut (fonction) -- IDENTIQUE pour les deux types (convention "fonction en haut")
    {
        std::string lab; fxc_fit_label(key, lab);
        petitchiffre.Print(lab.c_str(), cx - petitchiffre.TextWidth(lab.c_str())/2, top - 6);
    }

    // BAS : valeur DMX (continu) ou  DECLENCHEUR DU MENU DE MODES  " nom v "  (grosses roues)
    int by = top + h + 16;
    if(slotted){
        int bw = FXC_ENC_DX, bh = 18;                 // declencheur du menu deroulant sous la molette
        Rect Btn(Vec2D(cx - bw/2, by - 13), Vec2D(bw, bh));
        Btn.SetRoundness(4);
        Btn.SetLineWidth(epaisseur_ligne_fader);
        Btn.Draw(CouleurGrisMoyen);
        Btn.DrawOutline(hovered ? Rgba(1,1,1) : CouleurGrisClair);
        petitchiffre.Print("v", cx + FXC_ENC_DX/2 - 9, by);   // indicateur "deroulant"
        std::string sn = mixed ? std::string("\xE2\x80\xA6") : slotName;
        int maxw = FXC_ENC_DX - 20;
        if(petitchiffre.TextWidth(sn.c_str())>maxw){
            const char* ell="\xE2\x80\xA6";
            while(!sn.empty()){ sn.pop_back(); std::string c=sn+ell; if(petitchiffre.TextWidth(c.c_str())<=maxw){ sn=c; break; } }
        }
        petitchiffre.Print(sn.c_str(), cx - 6 - petitchiffre.TextWidth(sn.c_str())/2, by);
    } else {
        std::string vs = fxc_value_text(key, refval, mixed);   // physique (unite) si pertinent, sinon %/DMX
        if(show_stage){   // [blind] comme l'espace circuits : scene (blanc) | preset (rouge)
            std::string ss = fxc_value_text(key, stageval, stagemixed);
            petitchiffre.Print(ss.c_str(), cx - petitchiffre.TextWidth(ss.c_str())/2, by);                 // scene
            petitchiffrerouge.Print(vs.c_str(), cx - petitchiffrerouge.TextWidth(vs.c_str())/2, by + 12);  // preset (dessous)
        } else {   // [LTP faders] comme l'espace circuits : scene en bleu ; si un fader a la main, sa valeur en orange dessous
            if(fxc_key_by_fader(key)){
                int sv; bool smx; std::string fs;
                if(fxc_is_int(key)){   // intensite : saisie (bleu) | niveau issu des faders (orange)
                    sv=refval; smx=mixed;
                    int fv; bool fmx, any; fxc_int_fader_value(fv, fmx, any);
                    fs = fxc_value_text(key, fv, fmx);
                } else {               // parametre : scene (bleu) | valeur imposee par le fader (orange)
                    fxc_value_and_mixed(key, sv, smx, false, true);
                    fs = vs;
                }
                std::string ss = fxc_value_text(key, sv, smx);
                circuitlevel.Print(ss.c_str(), cx - circuitlevel.TextWidth(ss.c_str())/2, by);
                circuitfaderlevel.Print(fs.c_str(), cx - circuitfaderlevel.TextWidth(fs.c_str())/2, by + 12);
            } else {
                circuitlevel.Print(vs.c_str(), cx - circuitlevel.TextWidth(vs.c_str())/2, by);
            }
        }
    }
}

// Rendu "boutons de modes empiles" (tous les modes visibles) : occupe la colonne de la molette.
// Chaque mode = un bouton ; l'actif surligne. Reserve aux canaux a PEU de modes (fxc_is_buttonlist).
static void fxc_draw_buttonlist(int cx, int cy, const std::string& key, const wc::Channel* ch,
                                int activeIdx, bool mixed, bool hovered)
{
    int nb = (int)ch->slots.size();
    if(nb<1) return;
    int w = FXC_ENC_DX - 6, left = cx - w/2;
    int top = cy - FXC_ROL_H/2;
    int bh = FXC_ROL_H / nb;

    std::string lab; fxc_fit_label(key, lab);   // libelle d'attribut en haut (aligne avec les molettes)
    petitchiffre.Print(lab.c_str(), cx - petitchiffre.TextWidth(lab.c_str())/2, top - 6);

    for(int i=0;i<nb;i++){
        int y0 = top + i*bh;
        Rect Btn(Vec2D(left, y0+1), Vec2D(w, bh-2));
        Btn.SetRoundness(3);
        Btn.SetLineWidth(epaisseur_ligne_fader);
        bool act = (!mixed && i==activeIdx);
        Btn.Draw(act ? CouleurFader : CouleurGrisAnthracite);       // mode actif surligne
        Btn.DrawOutline(hovered ? Rgba(1,1,1) : CouleurGrisClair);
        std::string sn = ch->slots[i].name;
        int maxw = w - 8;
        if(petitchiffre.TextWidth(sn.c_str())>maxw){
            const char* ell="\xE2\x80\xA6";
            while(!sn.empty()){ sn.pop_back(); std::string c=sn+ell; if(petitchiffre.TextWidth(c.c_str())<=maxw){ sn=c; break; } }
        }
        petitchiffre.Print(sn.c_str(), cx - petitchiffre.TextWidth(sn.c_str())/2, y0 + bh/2 + 4);
    }
}

// Geometrie du menu de modes ouvert (partagee dessin/clic). false si aucun / introuvable.
static bool fxc_dropdown_geom(int xf, int yf, const wc::Channel*& ch,
                              int& left, int& top, int& w, int& lw, int& row_h,
                              int& vis, int& nb, bool& has_sc, int& maxsc, int& active)
{
    if(g_fxc_drop_key.empty()) return false;
    ch = fxc_ref_channel(g_fxc_drop_key);
    if(!ch || ch->slots.empty()) return false;
    std::string disp[FXC_MAXENC]; int n=fxc_build_display(disp,FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp,n,cx_rel,content_w); fxc_clamp_scroll(content_w,xf);
    int idxCol=-1; for(int i=0;i<n;i++){ if(disp[i]==g_fxc_drop_key){ idxCol=i; break; } }
    if(idxCol<0) return false;
    int scx=fxc_scx(xf,idxCol,cx_rel), cy=yf+FXC_ENC_CY;
    nb=(int)ch->slots.size();
    row_h=16; const int max_vis=FXC_DROP_MAXVIS; w=130;
    left = scx - w/2;                          // borne FENETRE (la fenetre s'est agrandie pour loger le menu)
    if(left < xf+4) left=xf+4;
    if(left+w > xf+fixturectl_window_w-4) left=xf+fixturectl_window_w-4-w;

    vis = nb<max_vis ? nb : max_vis;
    int winBot = yf + fixturectl_window_h - 6;
    int winTop = yf + FXC_ENC_CY - FXC_ROL_H/2 - 28;   // sous les en-tetes de categorie
    int below  = cy + FXC_ROL_H/2 + 24;        // ancrage sous le declencheur
    if(below + vis*row_h + 4 <= winBot){
        top = below;
    } else {                                    // pas la place en bas : au-dessus, sinon clampe
        int aboveBot = cy + FXC_ROL_H/2 - 2;
        int fitUp = (aboveBot - winTop - 4)/row_h;
        int fitDn = (winBot - below - 4)/row_h;
        if(fitUp >= fitDn){ if(vis>fitUp)vis=fitUp; if(vis<1)vis=1; top = aboveBot - (vis*row_h+4); }
        else             { if(vis>fitDn)vis=fitDn; if(vis<1)vis=1; top = below; }
    }
    has_sc = nb > vis;
    maxsc = nb - vis; if(maxsc<0) maxsc=0;
    if(g_fxc_drop_scroll>maxsc)g_fxc_drop_scroll=maxsc; if(g_fxc_drop_scroll<0)g_fxc_drop_scroll=0;
    lw = has_sc ? w-16 : w-4;
    int o=(ch->coarse_addr>0 && ch->coarse_addr<514) ? (int)devval_edit_buffer()[ch->coarse_addr] : 0;
    active = fxc_slot_index(ch, o);
    return true;
}

// Dessine le menu de modes ouvert (appele en DERNIER, par-dessus les colonnes).
static void fxc_draw_dropdown(int xf, int yf)
{
    const wc::Channel* ch; int left,top,w,lw,row_h,vis,nb,maxsc,active; bool has_sc;
    if(!fxc_dropdown_geom(xf,yf,ch,left,top,w,lw,row_h,vis,nb,has_sc,maxsc,active)){ fxc_close_dropdown(); return; }
    Rect Box(Vec2D(left,top),Vec2D(w,vis*row_h+4)); Box.SetRoundness(4);
    Box.Draw(CouleurFond); Box.DrawOutline(CouleurFader);
    for(int v=0;v<vis;v++){
        int fi=v+g_fxc_drop_scroll; if(fi>=nb) break;
        int ry=top+2+v*row_h;
        bool hov=(window_focus_id==W_FIXTURECTL && mouse_x>left+2 && mouse_x<left+2+lw && mouse_y>ry && mouse_y<ry+row_h);
        Rect Row(Vec2D(left+2,ry),Vec2D(lw,row_h)); Row.SetRoundness(2);
        if(fi==active) Row.Draw(CouleurFader.WithAlpha(0.5f));
        else if(hov)   Row.Draw(CouleurGrisMoyen.WithAlpha(0.5f));
        Canvas::SetClipping(left+4,ry,lw-4,row_h);
        petitpetitchiffre.Print(ch->slots[fi].name.c_str(), left+6, ry+11);
        Canvas::DisableClipping();
    }
    if(has_sc){
        int bx=left+w-14, boxH=vis*row_h;
        Rect Up(Vec2D(bx,top+2),Vec2D(12,12)); Up.SetRoundness(2);
        Up.Draw(g_fxc_drop_scroll>0 ? CouleurGrisAnthracite : CouleurGrisMoyen.WithAlpha(0.3f));
        petitpetitchiffre.Print("^", bx+4, top+11);
        int dyb=top+boxH-10;
        Rect Dn(Vec2D(bx,dyb),Vec2D(12,12)); Dn.SetRoundness(2);
        Dn.Draw(g_fxc_drop_scroll<maxsc ? CouleurGrisAnthracite : CouleurGrisMoyen.WithAlpha(0.3f));
        petitpetitchiffre.Print("v", bx+4, dyb+9);
        // piste + pouce (ascenseur)
        int trTop=top+16, trH=boxH-32;
        if(trH>6){
            Rect Track(Vec2D(bx+3,trTop),Vec2D(6,trH)); Track.SetRoundness(2); Track.Draw(CouleurGrisAnthracite.WithAlpha(0.5f));
            int thumbH = trH*vis/nb; if(thumbH<8)thumbH=8; if(thumbH>trH)thumbH=trH;
            int thumbY = trTop + (maxsc>0 ? g_fxc_drop_scroll*(trH-thumbH)/maxsc : 0);
            Rect Thumb(Vec2D(bx+3,thumbY),Vec2D(6,thumbH)); Thumb.SetRoundness(2); Thumb.Draw(CouleurGrisMoyen);
        }
    }
}

// Rendu de la fenetre. xf/yf = coin haut-gauche.
int fixturectl_window(int xf, int yf)
{
    Rect FixturePanel(Vec2D(xf, yf), Vec2D(fixturectl_window_w, fixturectl_window_h));
    FixturePanel.SetRoundness(15);
    FixturePanel.SetLineWidth(epaisseur_bordure_fenetre);
    FixturePanel.Draw(CouleurFond);
    if (window_focus_id == W_FIXTURECTL) { FixturePanel.DrawOutline(CouleurFader); }   // (blind : signale par le badge + valeurs rouges, pas par le cadre)
    else                                 { FixturePanel.DrawOutline(CouleurLigne); }

    neuro.Print("CONTROL FIXTURES", xf + 100, yf + 30);

    fixturectl_wheel_hover[0] = 0;   // cible molette republiee chaque frame ("" = aucun encodeur survole)

    int nsel=0;
    for(int c=1;c<514;c++) if(Selected_Channel[c]==1) nsel++;

    std::string disp[FXC_MAXENC];
    int n = fxc_build_display(disp, FXC_MAXENC);

    char hdr[96];
    if(nsel==0) sprintf(hdr, "Select one or more channels");
    else        sprintf(hdr, "%d channel(s) selected", nsel);
    petitchiffre.Print(hdr, xf + 30, yf + 52);
    if(index_blind==1)   // [blind] badge : les molettes reglent la memoire en preset, pas la scene
    {
        char bl[48]; snprintf(bl, sizeof(bl), "BLIND : preset %d.%d", position_preset/10, position_preset%10);
        int bx = xf + 30 + petitchiffre.TextWidth(hdr) + 14;
        Rect Badge(Vec2D(bx, yf + 39), Vec2D(petitchiffre.TextWidth(bl) + 14, 18)); Badge.SetRoundness(5);
        Badge.Draw(CouleurSurvol);   // meme rouge que le bouton BLIND allume (command_button_view 754)
        petitchiffre.Print(bl, bx + 7, yf + 52);
    }

    // colonne de filtres de categorie a gauche (afficher/masquer par categorie)
    {
        int pc[FXC_CAT_N]; int npc = fxc_present_cats(pc);
        for(int i=0;i<npc;i++){
            int cat = pc[i];
            int by = yf + FXC_BTN_Y0 + i*(FXC_BTN_H+FXC_BTN_GAP);
            Rect B(Vec2D(xf+FXC_LEFT_X, by), Vec2D(FXC_LEFT_W, FXC_BTN_H)); B.SetRoundness(4);
            B.Draw(g_fxc_cat_hidden[cat] ? CouleurGrisAnthracite : CouleurGrisMoyen);   // actif = plus clair
            B.DrawOutline(CouleurGrisClair);
            petitchiffre.Print(fxc_category_name(cat), xf+FXC_LEFT_X+8, by+13);
        }
    }

    // poignee de redimensionnement (coin bas-droit) : petit triangle PLEIN, MEME couleur que le cadre
    // (CouleurFader si la fenetre est active, sinon CouleurLigne). Dessinee AVANT le retour "aucun device".
    {
        int gx = xf+fixturectl_window_w-1, gy = yf+fixturectl_window_h-1;   // aligne sur le cadre (coin bas-droit)
        const int S = 18;                                                   // taille du triangle
        for(int k=0;k<=S;k++)                                               // k=0 : base (large) en bas ; k=S : pointe en haut
            Line(Vec2D(gx-(S-k), gy-k), Vec2D(gx, gy-k))
                .Draw(window_focus_id==W_FIXTURECTL ? CouleurFader : CouleurLigne);
    }

    if(n<=0) return(0);

    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w); fxc_clamp_scroll(content_w, xf);
    int cy = yf + FXC_ENC_CY, VL = fxc_view_left(xf), VR = fxc_view_right(xf);

    // clip : borne gauche juste APRES les boutons (pas VL) -> le texte (en-tetes) peut s'afficher dans
    // la zone libre entre les boutons et la 1re roue ; borne droite = bord fenetre.
    int clipLeft = xf + FXC_LEFT_X + FXC_LEFT_W + 3;
    int clipTop = cy - FXC_ROL_H/2 - 36, clipBot = cy + FXC_ROL_H/2 + 44 + fxc_blind_dy();   // au-dessus des en-tetes de categorie
    Canvas::SetClipping(clipLeft, clipTop, VR-clipLeft, clipBot-clipTop);

    int prev_cat_all=-1, prev_scx_all=0, prev_vis_cat=-1;
    std::string hov_full; int hov_scx=0; bool hov_trunc=false, hov_top=false;   // label/slot survole (info-bulle) ; hov_top = libelle du haut
    bool fxc_actuating = !g_fxc_turning.empty() && (SDL_GetTicks()-g_fxc_turning_ms < 600);  // drag/molette en cours -> on ignore le survol
    for(int i=0;i<n;i++)
    {
        int scx = fxc_scx(xf, i, cx_rel);
        int cat = fxc_category(disp[i]);

        // separateur 2px au milieu du gap entre deux categories (clip gere les bords)
        if(prev_cat_all>=0 && cat!=prev_cat_all){
            int sx = (prev_scx_all + scx)/2;
            Rect Sep(Vec2D(sx-1, cy-FXC_ROL_H/2-4), Vec2D(2, FXC_ROL_H+8)); Sep.Draw(CouleurGrisClair);
        }

        bool culled = (scx+FXC_ROL_W/2+2 < VL || scx-FXC_ROL_W/2-2 > VR);
        if(!culled){
            // en-tete de categorie (centre) au 1er rouleau VISIBLE de chaque groupe
            if(cat != prev_vis_cat){
                const char* cn = fxc_category_name(cat); int cnw = petitchiffre.TextWidth(cn);
                int htx = scx - cnw/2;
                if(htx < clipLeft+1) htx = clipLeft+1;         // peut deborder dans la zone entre boutons et 1re roue
                if(htx + cnw > VR-1) htx = VR-1 - cnw;
                petitchiffre.Print(cn, htx, cy - FXC_ROL_H/2 - 24);
            }
            prev_vis_cat = cat;

            bool hov = (window_focus_id==W_FIXTURECTL &&
                        mouse_x>scx-FXC_ROL_W/2 && mouse_x<scx+FXC_ROL_W/2 && mouse_y>cy-FXC_ROL_H/2 && mouse_y<cy+FXC_ROL_H/2);
            int val; bool mixed; fxc_value_and_mixed(disp[i], val, mixed);
            const wc::Channel* refCh = fxc_ref_channel(disp[i]);
            bool slotted = fxc_is_slotted(refCh);
            bool btnlist = fxc_is_buttonlist(refCh);
            std::string slotName;
            if(slotted){ int si=fxc_slot_index(refCh, val); if(si>=0) slotName=refCh->slots[si].name; }
            if(btnlist) fxc_draw_buttonlist(scx, cy, disp[i], refCh, fxc_slot_index(refCh, val), mixed, hov);
            else if(index_blind==1){   // [blind] afficher aussi la valeur en scene
                int sval; bool smixed; fxc_value_and_mixed(disp[i], sval, smixed, true);
                fxc_draw_encoder(scx, cy, disp[i], val, mixed, hov, slotted, slotName, true, sval, smixed);
            }
            else        fxc_draw_encoder(scx, cy, disp[i], val, mixed, hov, slotted, slotName);
            if(hov){ strncpy(fixturectl_wheel_hover, disp[i].c_str(), 23); fixturectl_wheel_hover[23]=0; }
            // roue a crans actionnee (drag/molette souris) : montrer le NOM DE MODE sous la roue en info-bulle,
            // UNIQUEMENT s'il est trop long et rogne dans le declencheur -- exactement comme au survol.
            if(slotted && disp[i]==g_fxc_turning && (SDL_GetTicks()-g_fxc_turning_ms<600)){
                std::string sn = mixed ? std::string() : slotName;
                if(petitchiffre.TextWidth(sn.c_str()) > FXC_ENC_DX-24){   // meme seuil que l'info-bulle au survol
                    hov_full = sn; hov_trunc = true; hov_scx = scx; hov_top = false;
                    wc_request_refresh();
                }
            }
            // survol du LIBELLE D'ATTRIBUT (au-DESSUS du rouleau, "fonction en haut") -> info-bulle du nom complet
            // (les deux types : molette et canaux a modes -- ce sont ces libelles qui sont tronques a l'ecran)
            // Ignore pendant un drag/molette (fxc_actuating) : la souris ne doit pas declencher le survol.
            if(!fxc_actuating && window_focus_id==W_FIXTURECTL && mouse_x>scx-FXC_ENC_DX/2 && mouse_x<scx+FXC_ENC_DX/2
               && mouse_y>cy-FXC_ROL_H/2-16 && mouse_y<=cy-FXC_ROL_H/2){
                std::string tmp; hov_trunc=fxc_fit_label(disp[i],tmp); hov_full=fxc_label(disp[i]); hov_scx=scx; hov_top=true;
            }
            // survol du DECLENCHEUR de mode (SOUS le rouleau) -> info-bulle du nom de mode complet
            if(!fxc_actuating && slotted && window_focus_id==W_FIXTURECTL && mouse_x>scx-FXC_ENC_DX/2 && mouse_x<scx+FXC_ENC_DX/2
               && mouse_y>cy+FXC_ROL_H/2+6 && mouse_y<cy+FXC_ROL_H/2+22){
                hov_full = mixed?std::string():slotName; hov_trunc = petitchiffre.TextWidth(hov_full.c_str())>FXC_ENC_DX-24; hov_scx=scx; hov_top=false;
            }

            int hy = cy + FXC_ROL_H/2 + 26 + fxc_blind_dy();
            Rect Home(Vec2D(scx-16, hy), Vec2D(32,14)); Home.SetRoundness(3);
            Home.Draw(CouleurGrisAnthracite);
            Home.DrawOutline(CouleurGrisClair);
            petitpetitchiffre.Print("home", scx - petitpetitchiffre.TextWidth("home")/2, hy+11);
            // [devices] Freeze d'attribut : rouge = gele sur tous les selectionnes, rouge pale = sur certains
            int fz = fxc_freeze_state(disp[i]);
            Rect Frz(Vec2D(scx+18, hy), Vec2D(14,14)); Frz.SetRoundness(3);   // petit carre arrondi (comme home) a droite de home
            Frz.Draw(CouleurGrisAnthracite);
            if(fz==2) Frz.Draw(CouleurRed);
            else if(fz==1) Frz.Draw(CouleurRed.WithAlpha(0.4));
            Frz.DrawOutline(CouleurGrisClair);
            petitpetitchiffre.Print("F", scx+25 - petitpetitchiffre.TextWidth("F")/2, hy+11);
        }
        prev_cat_all = cat; prev_scx_all = scx;
    }

    Canvas::DisableClipping();

    // ascenseur horizontal (hors clip)
    {
        int x0, sbY, trackw, thumbx, thumbw;
        if(fxc_scrollbar_geom(xf, yf, content_w, x0, sbY, trackw, thumbx, thumbw))
        {
            Rect Track(Vec2D(x0, sbY), Vec2D(trackw, 8)); Track.SetRoundness(3); Track.Draw(CouleurGrisAnthracite);
            Rect Thumb(Vec2D(thumbx, sbY), Vec2D(thumbw, 8)); Thumb.SetRoundness(3); Thumb.Draw(CouleurGrisMoyen);
        }
    }

    // info-bulle FIXE : texte complet survole s'il est tronque. Ancree sur le rouleau, AU-DESSUS pour un
    // libelle du haut (s'il y a la place), sinon SOUS le bouton home.
    if(!hov_full.empty() && hov_trunc){
        int tw = petitchiffre.TextWidth(hov_full.c_str())+10;
        int tx = hov_scx - tw/2;
        if(tx < xf+4) tx = xf+4;
        if(tx+tw > xf+fixturectl_window_w-4) tx = xf+fixturectl_window_w-4-tw;
        int ty = cy + FXC_ROL_H/2 + 52 + fxc_blind_dy();                          // defaut : sous le bouton home
        if(hov_top && cy - FXC_ROL_H/2 - 41 >= yf + 18) ty = cy - FXC_ROL_H/2 - 30;   // libelle du haut : au-dessus
        Rect Tip(Vec2D(tx, ty-11), Vec2D(tw,14)); Tip.SetRoundness(3);
        Tip.Draw(CouleurGrisAnthracite); Tip.DrawOutline(CouleurFader);
        petitchiffre.Print(hov_full.c_str(), tx+5, ty);
    }

    fxc_draw_dropdown(xf, yf);   // menu de modes ouvert : par-dessus les colonnes
    return(0);
}

// Attribut (clef) du bouton home VISIBLE situe sous (px,py), ou "" si aucun.
static std::string fxc_home_at_point(int xf, int yf, int px, int py)
{
    std::string disp[FXC_MAXENC]; int n = fxc_build_display(disp, FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w); fxc_clamp_scroll(content_w, xf);
    int cy = yf + FXC_ENC_CY, hy = cy + FXC_ROL_H/2 + 26 + fxc_blind_dy(), VL = fxc_view_left(xf), VR = fxc_view_right(xf);
    for(int i=0;i<n;i++){
        int scx = fxc_scx(xf, i, cx_rel);
        if(scx+16 < VL || scx-16 > VR) continue;
        if(px>scx-16 && px<scx+16 && py>hy && py<hy+14) return disp[i];
    }
    return std::string();
}

// [devices] Attribut (clef) du bouton frz VISIBLE sous (px,py), ou "".
static std::string fxc_freeze_at_point(int xf, int yf, int px, int py)
{
    std::string disp[FXC_MAXENC]; int n = fxc_build_display(disp, FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w); fxc_clamp_scroll(content_w, xf);
    int cy = yf + FXC_ENC_CY, hy = cy + FXC_ROL_H/2 + 26 + fxc_blind_dy(), VL = fxc_view_left(xf), VR = fxc_view_right(xf);
    for(int i=0;i<n;i++){
        int scx = fxc_scx(xf, i, cx_rel);
        if(scx+32 < VL || scx+18 > VR) continue;
        if(px>scx+18 && px<scx+32 && py>hy && py<hy+14) return disp[i];
    }
    return std::string();
}

// Bouton de filtre de categorie sous (px,py), ou -1.
static int fxc_button_at_point(int xf, int yf, int px, int py)
{
    int pc[FXC_CAT_N]; int npc = fxc_present_cats(pc);
    for(int i=0;i<npc;i++){
        int by = yf + FXC_BTN_Y0 + i*(FXC_BTN_H+FXC_BTN_GAP);
        if(px>xf+FXC_LEFT_X && px<xf+FXC_LEFT_X+FXC_LEFT_W && py>by && py<by+FXC_BTN_H) return pc[i];
    }
    return -1;
}

// Fleche de slot ("<" ou ">") sous (px,py) pour un rouleau a crans VISIBLE : renvoie la clef + dir (-1/+1), ou "".
static std::string fxc_arrow_at_point(int xf, int yf, int px, int py, int& dir)
{
    dir=0;
    std::string disp[FXC_MAXENC]; int n=fxc_build_display(disp,FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp,n,cx_rel,content_w); fxc_clamp_scroll(content_w,xf);
    int cy=yf+FXC_ENC_CY, VL=fxc_view_left(xf), VR=fxc_view_right(xf);
    int by = cy + FXC_ROL_H/2 + 16;   // ligne  < nom_du_mode >  sous le rouleau (cf. fxc_draw_encoder)
    if(py<by-10 || py>by+4) return std::string();
    for(int i=0;i<n;i++){
        int scx=fxc_scx(xf,i,cx_rel);
        if(scx+FXC_ROL_W/2<VL || scx-FXC_ROL_W/2>VR) continue;
        const wc::Channel* ch=fxc_ref_channel(disp[i]);
        if(!fxc_is_slotted(ch) || fxc_is_buttonlist(ch)) continue;   // button-list = boutons empiles, pas de fleches
        if(px>scx-FXC_ENC_DX/2 && px<scx-FXC_ENC_DX/2+14){ dir=-1; return disp[i]; }
        if(px>scx+FXC_ENC_DX/2-14 && px<scx+FXC_ENC_DX/2){ dir=+1; return disp[i]; }
    }
    return std::string();
}

// Bouton de mode empile sous (px,py) : renvoie la clef du canal + l'index du mode clique, ou "".
static std::string fxc_modebtn_at_point(int xf, int yf, int px, int py, int& outIdx)
{
    outIdx=-1;
    std::string disp[FXC_MAXENC]; int n=fxc_build_display(disp,FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp,n,cx_rel,content_w); fxc_clamp_scroll(content_w,xf);
    int cy=yf+FXC_ENC_CY, VL=fxc_view_left(xf), VR=fxc_view_right(xf);
    int top = cy - FXC_ROL_H/2;
    if(py<top || py>top+FXC_ROL_H) return std::string();
    for(int i=0;i<n;i++){
        int scx=fxc_scx(xf,i,cx_rel);
        if(scx+FXC_ROL_W/2<VL || scx-FXC_ROL_W/2>VR) continue;
        const wc::Channel* ch=fxc_ref_channel(disp[i]);
        if(!fxc_is_buttonlist(ch)) continue;
        int w=FXC_ENC_DX-6, left=scx-w/2;
        if(px<left || px>left+w) continue;
        int nb=(int)ch->slots.size(); if(nb<1) continue;
        int bh=FXC_ROL_H/nb;
        int idx=(py-top)/bh; if(idx<0)idx=0; if(idx>=nb)idx=nb-1;
        outIdx=idx; return disp[i];
    }
    return std::string();
}

// Declencheur du menu de modes ("nom v") sous (px,py) pour une grosse roue VISIBLE : renvoie la clef, ou "".
static std::string fxc_trigger_at_point(int xf, int yf, int px, int py)
{
    std::string disp[FXC_MAXENC]; int n=fxc_build_display(disp,FXC_MAXENC);
    int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp,n,cx_rel,content_w); fxc_clamp_scroll(content_w,xf);
    int cy=yf+FXC_ENC_CY, VL=fxc_view_left(xf), VR=fxc_view_right(xf);
    int by = cy + FXC_ROL_H/2 + 16;
    if(py<by-13 || py>by+5) return std::string();
    for(int i=0;i<n;i++){
        int scx=fxc_scx(xf,i,cx_rel);
        if(scx+FXC_ROL_W/2<VL || scx-FXC_ROL_W/2>VR) continue;
        const wc::Channel* ch=fxc_ref_channel(disp[i]);
        if(!fxc_is_slotted(ch) || fxc_is_buttonlist(ch)) continue;   // seules les grosses roues ont un menu
        if(px>scx-FXC_ENC_DX/2 && px<scx+FXC_ENC_DX/2) return disp[i];
    }
    return std::string();
}

// Ouvre le menu de modes pour <key> et AGRANDIT la fenetre (si besoin) pour loger la liste :
// le menu reste ainsi DANS la fenetre -> les clics sont traites normalement (pas de bagarre de focus).
static void fxc_open_dropdown(const std::string& key, int yf)
{
    g_fxc_drop_key = key; g_fxc_drop_scroll = 0;
    int needH = FXC_ENC_CY + FXC_ROL_H/2 + 24 + FXC_DROP_MAXVIS*16 + 10;
    int maxH  = SCREEN_H - 8 - yf; if(needH > maxH) needH = maxH;
    if(fixturectl_window_h < needH){
        if(g_fxc_drop_saved_h==0) g_fxc_drop_saved_h = fixturectl_window_h;   // memorise la taille d'origine
        fixturectl_window_h = needH;
    }
}
// Ferme le menu et RESTAURE la hauteur de la fenetre.
static void fxc_close_dropdown()
{
    g_fxc_drop_key.clear();
    if(g_fxc_drop_saved_h>0){ fixturectl_window_h = g_fxc_drop_saved_h; g_fxc_drop_saved_h = 0; }
}

// Clic quand le menu de modes est ouvert : ligne -> selection+ferme ; fleches -> defilement.
// Renvoie 1 si le clic est DANS le cadre (consomme), 0 sinon (laisse la fermeture aux autres handlers).
static int fxc_dropdown_click(int xf, int yf, int px, int py)
{
    const wc::Channel* ch; int left,top,w,lw,row_h,vis,nb,maxsc,active; bool has_sc;
    if(!fxc_dropdown_geom(xf,yf,ch,left,top,w,lw,row_h,vis,nb,has_sc,maxsc,active)) return 0;
    if(has_sc){
        int bx=left+w-14;
        if(px>bx && px<bx+12 && py>top+2 && py<top+14){ if(g_fxc_drop_scroll>0)g_fxc_drop_scroll--; return 1; }
        int dyb=top+vis*row_h-10;
        if(px>bx && px<bx+12 && py>dyb && py<dyb+12){ if(g_fxc_drop_scroll<maxsc)g_fxc_drop_scroll++; return 1; }
    }
    for(int v=0;v<vis;v++){
        int fi=v+g_fxc_drop_scroll; if(fi>=nb) break;
        int ry=top+2+v*row_h;
        if(px>left+2 && px<left+2+lw && py>ry && py<ry+row_h){ fxc_set_slot(g_fxc_drop_key, fi); fxc_close_dropdown(); return 1; }
    }
    if(px>=left && px<=left+w && py>=top && py<=top+vis*row_h+4) return 1;   // marge du cadre : consomme, reste ouvert
    fxc_close_dropdown();   // clic hors du menu -> fermer
    return 1;
}

// Ascenseur du menu : true si (px,py) est dans la PISTE. Si setScroll, positionne g_fxc_drop_scroll d'apres py.
static bool fxc_dropdown_scrollbar(int xf, int yf, int px, int py, bool setScroll)
{
    const wc::Channel* ch; int left,top,w,lw,row_h,vis,nb,maxsc,active; bool has_sc;
    if(!fxc_dropdown_geom(xf,yf,ch,left,top,w,lw,row_h,vis,nb,has_sc,maxsc,active)) return false;
    if(!has_sc) return false;
    int bx=left+w-14, boxH=vis*row_h, trTop=top+16, trH=boxH-32;
    if(trH<=6) return false;
    if(px<bx || px>bx+12 || py<trTop || py>trTop+trH) return false;   // hors piste (les fleches sont gerees a part)
    if(setScroll){
        int thumbH=trH*vis/nb; if(thumbH<8)thumbH=8; if(thumbH>trH)thumbH=trH;
        int sc = (trH-thumbH>0) ? (py - trTop - thumbH/2)*maxsc/(trH-thumbH) : 0;
        if(sc<0)sc=0; if(sc>maxsc)sc=maxsc;
        g_fxc_drop_scroll=sc;
    }
    return true;
}

// Etat du menu de modes (utilise par MAIN pour verrouiller le focus, et channels_core pour la molette).
bool fxc_dropdown_open(){ return !g_fxc_drop_key.empty(); }
bool fxc_dropdown_wheel(int delta){   // delta>0 = molette vers le haut ; renvoie true si consomme
    if(g_fxc_drop_key.empty()) return false;
    g_fxc_drop_scroll -= delta; if(g_fxc_drop_scroll<0) g_fxc_drop_scroll=0;   // borne haute clampee par fxc_dropdown_geom
    return true;
}

// Logique : drag vertical d'un encodeur = delta relatif (spin). Appelee bouton maintenu.
int do_logical_fixturectl(int xf, int yf)
{
    // detection d'un NOUVEAU grab via l'identite du clic (mouse_click_x/y fige a l'appui)
    static int         last_click_x = -999999, last_click_y = -999999;
    static std::string drag_key;              // "" = pas de drag d'encodeur
    static bool        drag_scroll = false;   // drag de la barre horizontale
    static bool        drag_resize = false;   // drag de la poignee de redimensionnement
    static int         drag_prev_y = 0;

    // menu de modes ouvert. On teste CHAQUE FRAME si le CLIC D'ORIGINE (mouse_click, fige a l'appui et
    // stable pendant tout le drag) etait sur la PISTE de l'ascenseur -> drag du pouce ; sinon clic normal
    // (ligne / fleche / dehors). Pas de drapeau persistant (qui restait colle a true apres un drag).
    if(!g_fxc_drop_key.empty()){
        if(mouse_button==1 && fxc_dropdown_scrollbar(xf, yf, mouse_click_x, mouse_click_y, false)){
            fxc_dropdown_scrollbar(xf, yf, mouse_x, mouse_y, true);   // suit la souris (pas de mouse_released : rappel chaque frame)
            return(0);
        }
        if(fxc_dropdown_click(xf, yf, mouse_x, mouse_y)){ mouse_released=1; return(0); }
    }
    // Pendant un drag DEJA EN COURS (molette / ascenseur / redimensionnement), la souris ne doit RIEN
    // declencher d'autre : on saute les handlers de clic (categories, declencheurs, boutons de mode) qui
    // testent la position COURANTE de la souris. (Meme principe que le verrou du volume des audio players.)
    // Le test "clic inchange" evite de sauter le tout premier frame d'un nouveau clic.
    bool dragging_now = (mouse_button==1)
                     && (mouse_click_x==last_click_x && mouse_click_y==last_click_y)
                     && (!drag_key.empty() || drag_scroll || drag_resize);
    if(!dragging_now)
    {
    // filtres de categorie : clic SIMPLE fiable -> on consomme le clic (mouse_released=1) pour ne pas
    // dependre du deplacement de la souris (sinon re-cliquer au meme pixel ne re-declenchait pas).
    {
        int bc = fxc_button_at_point(xf, yf, mouse_x, mouse_y);
        if(bc>=0){ g_fxc_cat_hidden[bc] = !g_fxc_cat_hidden[bc]; mouse_released=1; return(0); }
    }
    // declencheur du menu de modes (grosses roues) : clic -> ouvrir / fermer (consomme)
    {
        std::string tk = fxc_trigger_at_point(xf, yf, mouse_x, mouse_y);
        if(!tk.empty()){
            if(g_fxc_drop_key==tk) fxc_close_dropdown();
            else                   fxc_open_dropdown(tk, yf);
            mouse_released=1; return(0);
        }
    }
    // boutons de modes empiles : clic simple -> aller directement au mode (consomme)
    {
        int si=-1; std::string bk = fxc_modebtn_at_point(xf, yf, mouse_x, mouse_y, si);
        if(!bk.empty()){ fxc_set_slot(bk, si); mouse_released=1; return(0); }
    }
    }   // fin if(!dragging_now)

    if(mouse_click_x != last_click_x || mouse_click_y != last_click_y)
    {
        last_click_x = mouse_click_x; last_click_y = mouse_click_y;
        drag_key.clear(); drag_scroll = false; drag_resize = false;

        bool in_grip = mouse_click_x>xf+fixturectl_window_w-16 && mouse_click_x<xf+fixturectl_window_w+4
                    && mouse_click_y>yf+fixturectl_window_h-16 && mouse_click_y<yf+fixturectl_window_h+4;
        std::string home_key = in_grip ? std::string() : fxc_home_at_point(xf, yf, mouse_click_x, mouse_click_y);

        std::string frz_key = (in_grip || !home_key.empty()) ? std::string() : fxc_freeze_at_point(xf, yf, mouse_click_x, mouse_click_y);

        if(in_grip){ drag_resize = true; }
        else if(!home_key.empty()){ fxc_apply_home(home_key); }
        else if(!frz_key.empty()){ fxc_apply_freeze(frz_key); wc_request_refresh(); }
        else
        {
            // ascenseur horizontal ?
            std::string disp[FXC_MAXENC]; int n = fxc_build_display(disp, FXC_MAXENC);
            int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w); fxc_clamp_scroll(content_w, xf);
            int x0, sbY, trackw, thumbx, thumbw;
            bool has_sb = fxc_scrollbar_geom(xf, yf, content_w, x0, sbY, trackw, thumbx, thumbw);
            if(has_sb && mouse_click_x>x0 && mouse_click_x<x0+trackw && mouse_click_y>sbY-5 && mouse_click_y<sbY+13)
                drag_scroll = true;
            else
                drag_key = fxc_attr_at_point(xf, yf, mouse_click_x, mouse_click_y);
        }
        drag_prev_y  = mouse_y;
    }

    if(drag_resize)   // redimensionner : coin bas-droit suit la souris (bornes mini/ecran)
    {
        int nw = mouse_x - xf, nh = mouse_y - yf;
        if(nw<340) nw=340; if(nh<340) nh=340;   // hauteur mini : loge en-tetes + rouleaux + home + tooltip + scrollbar
        if(nw>SCREEN_W-xf-8) nw=SCREEN_W-xf-8;
        if(nh>SCREEN_H-yf-8) nh=SCREEN_H-yf-8;
        fixturectl_window_w = nw; fixturectl_window_h = nh;
    }
    else if(drag_scroll)   // defilement fluide : le pouce (au pixel) suit la souris
    {
        std::string disp[FXC_MAXENC]; int n = fxc_build_display(disp, FXC_MAXENC);
        int cx_rel[FXC_MAXENC], content_w; fxc_layout(disp, n, cx_rel, content_w);
        int x0, sbY, trackw, thumbx, thumbw; fxc_scrollbar_geom(xf, yf, content_w, x0, sbY, trackw, thumbx, thumbw);
        int maxs = content_w - fxc_view_w(xf); if(maxs<0) maxs=0;
        if(trackw>thumbw){
            int rel = mouse_x - x0 - thumbw/2;
            int px  = (int)((long)rel*maxs/(trackw-thumbw));
            if(px<0) px=0; if(px>maxs) px=maxs;
            g_fxc_scroll_px = px;
        }
    }
    else if(!drag_key.empty())
    {
        int dy = drag_prev_y - mouse_y;   // haut = +, bas = - (frame a frame, relatif)
        if(dy != 0)
        {
            bool fine = (SDL_GetModState() & KMOD_CTRL) || index_false_control == 1;
            int unit  = fine ? 1 : 257;   // fin = 1/65535 ; grossier = 1 DMX
            fxc_apply_delta(drag_key.c_str(), dy * unit);
            drag_prev_y = mouse_y;
        }
        fxc_mark_turning(drag_key.c_str());   // valeur en info-bulle pendant tout le drag (meme tenu immobile)
    }
    return(0);
}
