/*-------------------------------------------------------------------------------------------------------------
                                 |
          CWWWWWWWW              | Copyright (C) 2009-2013  Christoph Guillermet
       WWWWWWWWWWWWWWW           |
     WWWWWWWWWWWWWWWWWWW         | This file is part of White Cat.
    WWWWWWWWWWWWWWWWWCWWWW       |
   WWWWWWWWWWWWWWWWW tWWWWW      | White Cat is free software: you can redistribute it and/or modify
  WWWW   WWWWWWWWWW  tWWWWWW     | it under the terms of the GNU General Public License as published by
 WWWWWt              tWWWWWWa    | the Free Software Foundation, either version 2 of the License, or
 WWWWWW               WWWWWWW    | (at your option) any later version.
WWWWWWWW              WWWWWWW    |
WWWWWWWW               WWWWWWW   | White Cat is distributed in the hope that it will be useful,
WWWWWWW               WWWWWWWW   | but WITHOUT ANY WARRANTY; without even the implied warranty of
WWWWWWW      CWWW    W WWWWWWW   | MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
WWWWWWW            aW  WWWWWWW   | GNU General Public License for more details.
WWWWWWWW           C  WWWWWWWW   |
 WWWWWWWW            CWWWWWWW    | You should have received a copy of the GNU General Public License
 WWWWWWWWW          WWWWWWWWW    | along with White Cat.  If not, see <http://www.gnu.org/licenses/>.
  WWWWWWWWWWC    CWWWWWWWWWW     |
   WWWWWWWWWWWWWWWWWWWWWWWW      |
    WWWWWWWWWWWWWWWWWWWWWW       |
      WWWWWWWWWWWWWWWWWWa        |
        WWWWWWWWWWWWWWW          |
           WWWWWWWWt             |
                                 |
---------------------------------------------------------------------------------------------------------------*/

/**

* \file trichro_visu2.cpp
* \brief {GUI fonctions for the color whell}
* \author Christoph Guillermet
* \version {0.8.6.3}
* \date {12/02/2015}

 White Cat {- categorie} {- sous categorie {- sous categorie}}

*   GUI fonctions pour la fenêtre de roue de couleur en trichromie
*
*   GUI fonctions for the color whell window
*
**/


#include "wc_tus.h"
#include "gui_boutons_rebuild1.h"
#include "fixturectl_visu.h"   // [color] fxc_count_selected_color_devices
#include "wc_scrollbar.h"      // [color] ascenseur commun (liste des gelatines)
#define PI 3.14116

// [color] valeur 0-255 affichee en % (0-100) ou en DMX (0-255) selon le reglage d'affichage (dmx_view), comme l'espace circuits
static inline int trichro_lvl(int v){ return dmx_view ? v : (v*100+127)/255; }   // arrondi : 255 -> 100 (la troncature /2.55 plafonnait a 99)

int Interface_Trichromie(int xchroma, int ychroma, int rayon, int largeurchroma)
{

//background window
Rect TrichroBackground(Vec2D (xchroma-158, ychroma-236 ), Vec2D ( 315+(show_gel_list*gel_size_window),549)); // [color] +30 en haut (onglets DOCKS / DEVICES), -31 en bas (presets resserres)
TrichroBackground.SetRoundness(15);
TrichroBackground.SetLineWidth(epaisseur_bordure_fenetre);
TrichroBackground.Draw(CouleurFond);
TrichroBackground.DrawOutline(window_focus_id==902 ? CouleurFader : CouleurLigne);


///////////////////////////////roue de couleur///////////////////////////////////////////
// Rendu pixel par pixel dans un buffer CPU → SDL_Texture streaming.
// Pas de gaps, pas de render-to-texture, pas de problème de transparence D3D.
{
    static SDL_Texture* wc_wheel_tex = nullptr;
    static int wc_wheel_rayon = -1;

    if (!wc_wheel_tex || wc_wheel_rayon != rayon) {
        if (wc_wheel_tex) { SDL_DestroyTexture(wc_wheel_tex); wc_wheel_tex = nullptr; }
        int sz = (rayon + 17) * 2;
        if (wc_sdl_renderer) {
            wc_wheel_tex = SDL_CreateTexture(wc_sdl_renderer,
                SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, sz, sz);
        }
        if (wc_wheel_tex) {
            SDL_SetTextureBlendMode(wc_wheel_tex, SDL_BLENDMODE_BLEND);
            void* raw; int pitch;
            if (SDL_LockTexture(wc_wheel_tex, nullptr, &raw, &pitch) == 0) {
                float cx = sz * 0.5f, cy = sz * 0.5f;
                float r_in  = (float)(rayon - 16);
                float r_out = (float)(rayon + 16);
                for (int py = 0; py < sz; py++) {
                    Uint32* row = (Uint32*)((Uint8*)raw + py * pitch);
                    float dy = py - cy;
                    for (int px = 0; px < sz; px++) {
                        float dx = px - cx;
                        float r = sqrtf(dx*dx + dy*dy);
                        if (r >= r_in && r <= r_out) {
                            float hue = atan2f(dy, dx) * (180.0f / 3.14159265f);
                            if (hue < 0.0f) hue += 360.0f;
                            int rc2, gc2, bc2;
                            hsv_to_rgb(hue, 1.0f, 1.0f, &rc2, &gc2, &bc2);
                            row[px] = (0xFFu << 24) | ((Uint32)rc2 << 16) | ((Uint32)gc2 << 8) | bc2;
                        } else {
                            row[px] = 0; // transparent
                        }
                    }
                }
                SDL_UnlockTexture(wc_wheel_tex);
            }
            wc_wheel_rayon = rayon;
        }
    }

    if (wc_wheel_tex) {
        int sz = (rayon + 17) * 2;
        SDL_Rect dst = {xchroma - sz/2, ychroma - sz/2, sz, sz};
        SDL_RenderCopy(wc_sdl_renderer, wc_wheel_tex, nullptr, &dst);
    } else {
        // Fallback
        for (hcl = 0; hcl < 360; hcl += 0.1f) {
            xcl = cos(hcl*PI/180.0)*(rayon+16);
            ycl = sin(hcl*PI/180.0)*(rayon+16);
            hsv_to_rgb(hcl, 1.0f, 1.0f, &rcl, &gcl, &bcl);
            Line(Vec2D(xchroma,ychroma),Vec2D(xchroma+xcl,ychroma+ycl)).Draw(Rgba(rcl,gcl,bcl));
            if ((int)(hcl * 10) % 600 == 0) SDL_PumpEvents();
        }
    }
}


Circle MasqueNoir(Vec2D(xchroma,ychroma),rayon-17);
MasqueNoir.Draw(CouleurFond);

// Triangle HSV interne — Gouraud SDL2 (remplace triangle3d_f, qui était un stub no-op)
// La couleur du sommet teinte est calculée depuis position_curseur_hue_x/y
// (position sauvegardée dans le show → correcte dès l'ouverture, et mise à jour au clic).
{
    static SDL_Texture* wc_tri_tex = nullptr;
    static int wc_tri_sz = 0;
    static float wc_tri_cache_hx = -99999.f, wc_tri_cache_hy = -99999.f;
    static float wc_tri_cache_vxd = -99999.f, wc_tri_cache_vyd = -99999.f;
    static float wc_tri_cache_vxw = -99999.f, wc_tri_cache_vyw = -99999.f;
    static float wc_tri_cache_vxh = -99999.f, wc_tri_cache_vyh = -99999.f;

    int sz = (rayon + 5) * 2;

    // Teinte depuis la direction curseur → centre de la roue
    float hue_dx = position_curseur_hue_x - (float)xchroma;
    float hue_dy = position_curseur_hue_y - (float)ychroma;
    float hue_deg = atan2f(hue_dy, hue_dx) * (180.0f / 3.14159265f);
    if (hue_deg < 0.0f) hue_deg += 360.0f;
    int hue_r, hue_g, hue_b;
    hsv_to_rgb(hue_deg, 1.0f, 1.0f, &hue_r, &hue_g, &hue_b);

    bool dirty = (!wc_tri_tex || wc_tri_sz != sz ||
        wc_tri_cache_hx != position_curseur_hue_x ||
        wc_tri_cache_hy != position_curseur_hue_y ||
        wc_tri_cache_vxd != vxd || wc_tri_cache_vyd != vyd ||
        wc_tri_cache_vxw != vxw || wc_tri_cache_vyw != vyw ||
        wc_tri_cache_vxh != vxh || wc_tri_cache_vyh != vyh);

    if (dirty && wc_sdl_renderer) {
        if (wc_tri_tex && wc_tri_sz != sz) { SDL_DestroyTexture(wc_tri_tex); wc_tri_tex = nullptr; }
        if (!wc_tri_tex) {
            wc_tri_tex = SDL_CreateTexture(wc_sdl_renderer, SDL_PIXELFORMAT_ARGB8888,
                                            SDL_TEXTUREACCESS_STREAMING, sz, sz);
            if (wc_tri_tex) { SDL_SetTextureBlendMode(wc_tri_tex, SDL_BLENDMODE_BLEND); wc_tri_sz = sz; }
        }
        if (wc_tri_tex) {
            void* raw; int pitch;
            if (SDL_LockTexture(wc_tri_tex, nullptr, &raw, &pitch) == 0) {
                // Effacement → transparent
                for (int py = 0; py < sz; py++)
                    memset((Uint8*)raw + py * pitch, 0, sz * 4);

                // Vertices dans le repère texture (texture centrée sur xchroma,ychroma)
                float half = sz * 0.5f;
                float ax = half + vxd, ay = half + vyd; // sommet noir
                float bx = half + vxw, by = half + vyw; // sommet blanc
                float cx = half + vxh, cy = half + vyh; // sommet teinte

                // Rastérisation barycentrique
                float denom = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy);
                if (fabsf(denom) > 0.5f) {
                    float inv_d = 1.0f / denom;
                    int ymin = (int)fminf(fminf(ay, by), cy);
                    int ymax = (int)ceilf(fmaxf(fmaxf(ay, by), cy));
                    int xmin = (int)fminf(fminf(ax, bx), cx);
                    int xmax = (int)ceilf(fmaxf(fmaxf(ax, bx), cx));
                    if (ymin < 0) ymin = 0; if (ymax >= sz) ymax = sz - 1;
                    if (xmin < 0) xmin = 0; if (xmax >= sz) xmax = sz - 1;

                    for (int py = ymin; py <= ymax; py++) {
                        Uint32* row = (Uint32*)((Uint8*)raw + py * pitch);
                        for (int px = xmin; px <= xmax; px++) {
                            float wa = ((by - cy) * (px - cx) + (cx - bx) * (py - cy)) * inv_d;
                            float wb = ((cy - ay) * (px - cx) + (ax - cx) * (py - cy)) * inv_d;
                            float wc = 1.0f - wa - wb;
                            if (wa >= -0.001f && wb >= -0.001f && wc >= -0.001f) {
                                Uint8 rc = (Uint8)(wb * 255 + wc * hue_r + 0.5f);
                                Uint8 gc = (Uint8)(wb * 255 + wc * hue_g + 0.5f);
                                Uint8 bc = (Uint8)(wb * 255 + wc * hue_b + 0.5f);
                                // ARGB8888 : A=255, R, G, B
                                row[px] = (0xFFu << 24) | ((Uint32)rc << 16) | ((Uint32)gc << 8) | bc;
                            }
                        }
                    }
                }
                SDL_UnlockTexture(wc_tri_tex);
            }
            wc_tri_cache_hx = position_curseur_hue_x;
            wc_tri_cache_hy = position_curseur_hue_y;
            wc_tri_cache_vxd = vxd; wc_tri_cache_vyd = vyd;
            wc_tri_cache_vxw = vxw; wc_tri_cache_vyw = vyw;
            wc_tri_cache_vxh = vxh; wc_tri_cache_vyh = vyh;
        }
    }
    if (wc_tri_tex) {
        SDL_Rect dst = {xchroma - sz/2, ychroma - sz/2, sz, sz};
        SDL_RenderCopy(wc_sdl_renderer, wc_tri_tex, nullptr, &dst);
    }
}


//
//AFFECTATION MIDI
if(Midi_Faders_Affectation_Type!=0 && window_focus_id==W_TRICHROMY)//config midi
  {
   if(mouse_x>xchroma-140 && mouse_x<xchroma+140 && mouse_y>ychroma-140 && mouse_y<ychroma+140)
  {
   Circle Color( Vec2D(xchroma-1,ychroma), 140 );
   Color.SetLineWidth(epaisseur_ligne_fader);
   Color.DrawOutline(CouleurBlind);
   }
 }

//affichage du pointeur de hue
 Circle monCurseurHue( Vec2D(position_curseur_hue_x, position_curseur_hue_y), 12 );
 monCurseurHue.SetLineWidth(epaisseur_ligne_fader);
 monCurseurHue.DrawOutline( CouleurLigne );


Circle monCurseurTriangle( Vec2D(xchroma+picker_x,ychroma+picker_y), 6 );
   monCurseurTriangle.SetLineWidth(epaisseur_ligne_fader);
   monCurseurTriangle.DrawOutline( CouleurLigne );



/////////////////[color] CIBLE : DOCKS / DEVICES////////////////////////////////
{   // onglets "classeur" : l'onglet actif se fond dans la fenetre, l'inactif est ferme par la ligne de base
const int yb=ychroma-198, th=26;
const int xr=xchroma+157;   // la ligne des onglets ne concerne que la partie roue
const int tx[2]={xchroma-70, xchroma+24}, tw[2]={90,100};
const char* tl[2]={"DOCKS","DEVICES"};
const bool on[2]={!trichro_target_devices, trichro_target_devices==1};
for(int pass=0;pass<2;pass++) for(int i=0;i<2;i++)
{
    if(on[i]!=(pass==1)) continue;   // inactif d'abord, actif par-dessus
    Rect r(Vec2D(tx[i],yb-th),Vec2D(tw[i],th+12));   // depasse de 12 sous la ligne : les arrondis du bas (rayon 8) restent caches
    r.SetRoundness(8);
    r.SetLineWidth(1);
    bool hov = window_focus_id==W_TRICHROMY && mouse_x>tx[i] && mouse_x<tx[i]+tw[i] && mouse_y>yb-th && mouse_y<yb;
    r.Draw(on[i] ? CouleurFond : (hov ? CouleurSurvol.WithAlpha(0.5f) : CouleurLigne.WithAlpha(0.08f)));
    r.DrawOutline(CouleurLigne.WithAlpha(on[i] ? 0.9f : 0.4f));
    Rect c(Vec2D(tx[i]-1,yb+1),Vec2D(tw[i]+2,12)); c.Draw(CouleurFond);   // efface le bas arrondi sous la ligne de base
    petitchiffre.Print(tl[i], tx[i]+tw[i]/2-petitchiffre.TextWidth(tl[i])/2, yb-9);
}
// ligne de base, interrompue sous l'onglet actif
int ia = on[0] ? 0 : 1;
if(ia==1) Line(Vec2D(tx[0],yb),Vec2D(tx[ia],yb)).Draw(CouleurLigne.WithAlpha(0.6f));   // commence au 1er onglet : ne coupe pas les ronds X / M
Line(Vec2D(tx[ia]+tw[ia],yb),Vec2D(xr-8,yb)).Draw(CouleurLigne.WithAlpha(0.6f));
}

if(trichro_target_devices)   // [color] a la place du choix trichro/quadri : nombre de devices pilotes
{
char tgt[48];
int nd=fxc_count_selected_color_devices();
if(nd==0) snprintf(tgt,sizeof(tgt),"No color device selected");
else snprintf(tgt,sizeof(tgt),"%d device%s selected",nd,nd>1?"s":"");
petitchiffre.Print(tgt,xchroma+5-petitchiffre.TextWidth(tgt)/2, ychroma-172);
}
else
{
/////////////////TRICHRO / QUADRI CHOOSE//////////////////////////////////////
Rect ChooseTriQuadri( Vec2D(xchroma-60,(ychroma-190)),Vec2D(130,30));
ChooseTriQuadri.SetRoundness(15);
ChooseTriQuadri.SetLineWidth(epaisseur_ligne_fader);
if(window_focus_id==W_TRICHROMY &&  mouse_x>xchroma-60 && mouse_x<xchroma+80 && mouse_y>ychroma-190 && mouse_y<ychroma-160)
{
ChooseTriQuadri.Draw(CouleurSurvol);

}
ChooseTriQuadri.DrawOutline(CouleurLigne);
if(index_quadri==0){petitchiffre.Print("TRICHROMY",xchroma-30, ychroma-172);}
else if(index_quadri==1){petitchiffre.Print("QUADRICHROMY",xchroma-45, ychroma-172);}

}   // [color] fin choix trichro/quadri

/////////////////////Gel LIST CALL///////////////////////////////////////////////////
Rect Show_Gel( Vec2D(xchroma+90,(ychroma-185)),Vec2D(60,20));
Show_Gel.SetRoundness(5);
Show_Gel.SetLineWidth(1);
Show_Gel.Draw(CouleurFader.WithAlpha(show_gel_list));
Show_Gel.DrawOutline(CouleurLigne);
petitchiffre.Print("GEL LIST",xchroma+95, ychroma-172);

/////////////////////AFFECTATION ON / OFF AUX DOCKS FADERS///////////////////////////
if(!trichro_target_devices)   // [color] gradateurs seulement
{

Rect AffectTriTo( Vec2D(xchroma+20,(ychroma+269)),Vec2D(130,30));
AffectTriTo.SetRoundness(15);
AffectTriTo.SetLineWidth(epaisseur_ligne_fader);
if (index_affect_color_to_dock==1){AffectTriTo.Draw(CouleurFader);}
AffectTriTo.DrawOutline(CouleurLigne);
petitchiffre.Print("AFFECT TO DOCK",xchroma+35, ychroma+288);

//PASTE ON THE FLY MODE
Rect PasteTriTo( Vec2D(xchroma-150,(ychroma+269)),Vec2D(130,30));
PasteTriTo.SetRoundness(15);
PasteTriTo.SetLineWidth(epaisseur_ligne_fader);
if (index_paste_on_the_fly==1){PasteTriTo.Draw(CouleurBlind);}
PasteTriTo.DrawOutline(CouleurLigne);
petitpetitchiffre.Print("PASTE ON THE FLY",xchroma-135, ychroma+288);



}   // [color] fin affect / paste

/////////////////////DOCKING DES COULEURS////////////////////////////////////////
//emplacement des box pour actions de storage RVB sur 6 presets
Rect RedBox(Vec2D(xchroma-130,ychroma+165),Vec2D(50,20));
RedBox.SetRoundness(10);
RedBox.SetLineWidth(epaisseur_ligne_fader);
RedBox.Draw(Rgba::RED);
RedBox.DrawOutline(CouleurLigne);

Rect GreenBox(Vec2D(xchroma-65,ychroma+165),Vec2D(50,20));
GreenBox.SetRoundness(10);
GreenBox.SetLineWidth(epaisseur_ligne_fader);
GreenBox.Draw(Rgba::GREEN.WithAlpha(0.7));
GreenBox.DrawOutline(CouleurLigne);

Rect BlueBox(Vec2D(xchroma,ychroma+165),Vec2D(50,20));
BlueBox.SetRoundness(10);
BlueBox.SetLineWidth(epaisseur_ligne_fader);
BlueBox.Draw(Rgba::BLUE);
BlueBox.DrawOutline(CouleurLigne);

if(!trichro_target_devices && index_quadri==1)   // [color] jaune : mode QUADRICHROMY seulement (masque en trichromie et en DEVICES)
{
Rect YellowBox(Vec2D(xchroma+65,ychroma+165),Vec2D(50,20));
YellowBox.SetRoundness(10);
YellowBox.SetLineWidth(epaisseur_ligne_fader);
if (index_quadri==1){YellowBox.Draw(Rgba::YELLOW);}
YellowBox.DrawOutline(CouleurLigne);
}
petitchiffre.Print(ol::ToString(trichro_lvl(my_red)),xchroma-115, ychroma+179);   // [color] % ou DMX selon CFG
petitchiffre.Print(ol::ToString(trichro_lvl(my_green)),xchroma-55, ychroma+179);
petitchiffre.Print(ol::ToString(trichro_lvl(my_blue)),xchroma+10, ychroma+179);
if(!trichro_target_devices && index_quadri==1) petitchiffrerouge.Print(ol::ToString(trichro_lvl(my_yellow)),xchroma+75, ychroma+179);



//midi out de la roue
Circle BMidiOut( xchroma+140,ychroma+110, 10);//box du fader
BMidiOut.SetLineWidth(epaisseur_ligne_fader);
if(midi_send_out[497]==1)
{
BMidiOut.Draw(CouleurBlind);
}
BMidiOut.DrawOutline(CouleurLigne);

raccrochage_midi_visuel_circulaire (xchroma, ychroma, 497, rayon, rayon);

//liaison visuelle au fader du cercle midi out
Line (Vec2D( xchroma+97,ychroma+100),Vec2D(xchroma+125,ychroma+100)).Draw(CouleurLigne);
Line (Vec2D(xchroma+125,ychroma+100),Vec2D(xchroma+125+8,ychroma+106)).Draw(CouleurLigne);


if(!trichro_target_devices)   // [color] color presets : gradateurs seulement
{
petitchiffre.Print("COLOR PRESETS",xchroma-65, ychroma+201);

//premiere rangee de dock colors
char string_allocation_col[7];
for (int dock_color=0;dock_color<4;dock_color++)
{
Rect DockBoxColor(Vec2D(xchroma-130+(65*dock_color),ychroma+209),Vec2D(50,20));
DockBoxColor.SetRoundness(5);
DockBoxColor.SetLineWidth(epaisseur_ligne_fader);
if(dock_color==dock_color_selected){DockBoxColor.Draw(CouleurFader); }
sprintf(string_allocation_col,"%d / %d",(colorpreset_linked_to_dock[dock_color][0]+1),(colorpreset_linked_to_dock[dock_color][1]+1));

//////////////////////////////////////////////////////////////////////////////////
petitchiffre.Print(string_allocation_col,xchroma-120+(65*dock_color),ychroma+224);

DockBoxColor.DrawOutline(CouleurLigne);
if(window_focus_id==W_TRICHROMY && mouse_x>xchroma-130+(65*dock_color) && mouse_x<xchroma-80+(65*dock_color) && mouse_y>ychroma+209 && mouse_y<ychroma+229)
{
petitchiffre.Print(string_allocation_col,xchroma-120+(65*dock_color),ychroma+224);
if( Midi_Faders_Affectation_Type!=0)
{DockBoxColor.DrawOutline(CouleurBlind); }
}


}
//deuxième rangee de dockcolors
for (int dock_colortwo=0;dock_colortwo<4;dock_colortwo++)
{
Rect DockBoxColor2(Vec2D(xchroma-130+(65*dock_colortwo),ychroma+235),Vec2D(50,20));   // [color] 2e rangee resserree (etait +255)
DockBoxColor2.SetRoundness(5);
DockBoxColor2.SetLineWidth(epaisseur_ligne_fader);
if((dock_colortwo+4)==dock_color_selected){DockBoxColor2.Draw(CouleurFader); }
sprintf(string_allocation_col,"%d / %d",(colorpreset_linked_to_dock[dock_colortwo+4][0]+1),(colorpreset_linked_to_dock[dock_colortwo+4][1]+1));
petitchiffre.Print(string_allocation_col,xchroma-120+(65*dock_colortwo),ychroma+250);

DockBoxColor2.DrawOutline(CouleurLigne);
if(window_focus_id==W_TRICHROMY && mouse_x>xchroma-130+(65*dock_colortwo) && mouse_x<xchroma-80+(65*dock_colortwo) && mouse_y>ychroma+235 && mouse_y<ychroma+255)
{
petitchiffre.Print(string_allocation_col,xchroma-120+(65*dock_colortwo),ychroma+250);
if(Midi_Faders_Affectation_Type!=0)
{DockBoxColor2.DrawOutline(CouleurBlind); }
}

}

}   // [color] fin color presets

//GEL LIST
if(show_gel_list==1)
{
//Line (Vec2D( xchroma+170,ychroma-180),Vec2D(xchroma+170,ychroma+260)).Draw(CouleurLigne);

Rect mytype_of_gel(Vec2D((xchroma+180),ychroma-215),Vec2D(70,20));
mytype_of_gel.SetLineWidth(1);
mytype_of_gel.DrawOutline(CouleurLigne);
switch(index_gel_type_selected)
{
case 0:
    petitchiffre.Print("LEE",xchroma+210, ychroma-202);
break;
case 1:
    petitchiffre.Print("ROSCO",xchroma+196, ychroma-202);
break;
case 2:
    petitchiffre.Print("GAMCOLOR",xchroma+182, ychroma-202);
break;
case 3:
    petitchiffre.Print("APOLLO",xchroma+190, ychroma-202);
break;
default:
break;
}


Rect mytype_of_list(Vec2D((xchroma+260),ychroma-215),Vec2D(70,20));
mytype_of_list.SetLineWidth(1);
mytype_of_list.DrawOutline(CouleurLigne);
switch((int)show_designer_list)
{
case 0:
    petitchiffre.Print("NUMERIC",xchroma+270, ychroma-202);
break;
case 1:
    petitchiffre.Print("DESIGNER",xchroma+267, ychroma-202);
break;
default:
break;
}

//call my gel
Rect call_my_number(Vec2D((xchroma+340),ychroma-215),Vec2D(50,20));
call_my_number.SetRoundness(5);
call_my_number.SetLineWidth(1);
call_my_number.DrawOutline(CouleurLigne.WithAlpha(0.5));
if(window_focus_id==W_TRICHROMY && mouse_x>xchroma+340 && mouse_x<xchroma+390 && mouse_y>ychroma-215 && mouse_y<ychroma-195)
{
call_my_number.DrawOutline(CouleurLigne);
}
petitchiffre.Print(ol::ToString(call_ref_number),xchroma+345,ychroma-202);



//petitpetitchiffre.Print(ol::ToString(gel_position[index_gel_type_selected]),xchroma+460,ychroma-203);
Rect Transm(Vec2D(xchroma+510,ychroma-215),Vec2D(40,20));
Transm.SetRoundness(5);
Transm.Draw(CouleurBlind.WithAlpha(index_use_transmission));
Transm.DrawOutline(CouleurLigne.WithAlpha(0.6));
petitchiffre.Print("Trans.",xchroma+512,ychroma-203);

//affichage des gélats
Rect CarreColor(Vec2D(0,0),Vec2D(16,16));
Rect Underline(Vec2D(0,0),Vec2D(310,16));
volatile bool one_line=0;//one line on two

// [color] ascenseur (remplace les ronds - / +) ; seules les gelatines chargees sont listees (plus de lignes vides)
{
static int gel_last_z = 0;
static int gel_drag_start_y = 0, gel_drag_start_pos = 0;
int tot = nb_gels[index_gel_type_selected];
wc_scrollbar_wheel(W_TRICHROMY, xchroma+175, ychroma-180, 395, 30*16, &gel_position[index_gel_type_selected], tot, 30, &gel_last_z);
wc_scrollbar_logic(W_TRICHROMY, xchroma+556, ychroma-180, 30*16, &gel_position[index_gel_type_selected], tot, 30,
                   &gel_scroll_dragging, &gel_drag_start_y, &gel_drag_start_pos);
wc_scrollbar_draw(xchroma+556, ychroma-180, 30*16, gel_position[index_gel_type_selected], tot, 30, gel_scroll_dragging);
}
for(int i=0;i<30;i++)
{
if(gel_position[index_gel_type_selected]+i >= nb_gels[index_gel_type_selected]) break;   // [color] fin de liste
one_line=toggle(one_line);//just for data visualisation
Underline.MoveTo(Vec2D(xchroma+175,ychroma-180+(i*16)));
Underline.Draw(CouleurLigne.WithAlpha(0.2*one_line));//une ligne sur deux
if(window_focus_id==W_TRICHROMY && mouse_x>xchroma+175 && mouse_x<xchroma+505 && mouse_y>ychroma-180+(i*16) && mouse_y<ychroma-164+(i*16) )   // [color] carre de couleur inclus
{
Underline.DrawOutline(CouleurLigne);
}
petitchiffre.Print(ol::ToString(refs_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i]),xchroma+180,ychroma-168+(i*16));
petitchiffre.Print(name_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i],xchroma+215,ychroma-168+(i*16));
petitpetitchiffre.Print(ol::ToString(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][0]),xchroma+410,ychroma-168+(i*16));
petitpetitchiffre.Print(ol::ToString(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][1]),xchroma+435,ychroma-168+(i*16));
petitpetitchiffre.Print(ol::ToString(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][2]),xchroma+460,ychroma-168+(i*16));

CarreColor.MoveTo(Vec2D(xchroma+487,ychroma-180+(i*16)));
CarreColor.Draw(CouleurLigne);
Rgba TmpColor (float(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][0])/255,
                       float(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][1])/255,
                       float(rvb_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i][2])/255);
petitpetitchiffre.Print(ol::ToString(gel_transimission[index_gel_type_selected][gel_position[index_gel_type_selected]+i]),xchroma+515,ychroma-168+(i*16));

CarreColor.Draw(TmpColor);
CarreColor.DrawOutline(CouleurFond);
}


}

return(0);
}
/////////////////////////////////////////////////////////////////


