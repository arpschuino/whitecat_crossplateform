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

* \file trichro_core2.cpp
* \brief {Core fonctions for the color whell}
* \author Christoph Guillermet
* \version {0.8.6.3}
* \date {12/02/2015}

 White Cat {- categorie} {- sous categorie {- sous categorie}}

*   Core fonctions pour la fenêtre de roue de couleur en trichromie
*
*   Core fonctions for the color whell
*
**/

#include "wc_tus.h"
#include "gui_boutons_rebuild1.h"
#include "fixturectl_visu.h"   // [color] fxc_apply_rgb_to_selected

#define PI 3.14116

// defined in save_show.cpp
int load_gel_list_numerical();
int load_gel_list_designer();

/*BITMAP *bmp_buffer_trichro= create_bitmap(320, 200);
clear_bitmap(bmp_buffer_trichro);
destroy_bitmap(bmp_buffer_trichro);
//blit(bmp, screen, 0, 0, 0, 0, 320, 200);*/


int stock_etat_picker_dans_dockcolor(int dcolor_selected)
{
dock_color_type[dcolor_selected]=index_quadri;
x_y_picker_par_colordock[dcolor_selected][0]=(int)picker_x;
x_y_picker_par_colordock[dcolor_selected][1]=(int)picker_y;
angle_hue_par_colordock[dcolor_selected]=angle_snap;
picker_trichro[dcolor_selected][0]=r_pick;
picker_trichro[dcolor_selected][1]=v_pick;
picker_trichro[dcolor_selected][2]=b_pick;
picker_trichro[dcolor_selected][3]=my_yellow;

return(0);
}


int CounterClockWise ( double Pt0_X, double Pt0_Y, double Pt1_X, double Pt1_Y, double Pt2_X, double Pt2_Y )
{
 double dx1, dx2, dy1, dy2 ;
 /* Calcule les divers produits vectoriels */
 dx1 = Pt1_X - Pt0_X ;
 dy1 = Pt1_Y - Pt0_Y ;
 dx2 = Pt2_X - Pt0_X ;
 dy2 = Pt2_Y - Pt0_Y ;
 /* Verifie si les chiffres sont des zéros */
 if ( fabs(dx1) < ACCURACY_DOUBLE )
    dx1 = 0.0 ;
 if ( fabs(dx2) < ACCURACY_DOUBLE )
    dx2 = 0.0 ;
 if ( fabs(dy1) < ACCURACY_DOUBLE )
    dy1 = 0.0 ;
 if ( fabs(dy2) < ACCURACY_DOUBLE )
    dy2 = 0.0 ;
 /* Teste les conditions */
 if ( (dx1*dy2) > (dy1*dx2) )
     return (+1);
 if ( (dx1*dy2) < (dy1*dx2) )
     return (-1);
 if ( ((dx1*dx2) < 0.0) || ((dy1*dy2) < 0.0) )
     return (-1);
 if ( (dx1*dx1+dy1*dy1) < (dx2*dx2+dy2*dy2) )
     return (+1);
 return (0) ;
}




int do_colors()
{
if(trichro_target_devices) return(0);   // [color] cible DEVICES : les docks gradateurs ne bougent pas
int lefaderacolorer=colorpreset_linked_to_dock[dock_color_selected][0];
int ledockacolorer=colorpreset_linked_to_dock[dock_color_selected][1];

if(dock_color_type[dock_color_selected]==0)//trichro
{
 for (int  doC=1;doC<514;doC++)
 {
 if(dock_color_channels[dock_color_selected][0][doC]==1)
 {dock_color_buffer_C[dock_color_selected][doC]=my_red;
 FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 else  if(dock_color_channels[dock_color_selected][1][doC]==1)
 { dock_color_buffer_C[dock_color_selected][doC]=my_green;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 else  if(dock_color_channels[dock_color_selected][2][doC]==1)
 { dock_color_buffer_C[dock_color_selected][doC]=my_blue;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 }
}
else if(dock_color_type[dock_color_selected]==1)//quadri, desaturation par le jaune
{
 for (int  doC=1;doC<513;doC++)
 {
 if(dock_color_channels[dock_color_selected][0][doC]==1)
 {dock_color_buffer_C[dock_color_selected][doC]=my_red;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 else  if(dock_color_channels[dock_color_selected][1][doC]==1)
 { dock_color_buffer_C[dock_color_selected][doC]=my_green;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 else  if(dock_color_channels[dock_color_selected][2][doC]==1)
 { dock_color_buffer_C[dock_color_selected][doC]=my_blue;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
  else  if(dock_color_channels[dock_color_selected][3][doC]==1)
 { dock_color_buffer_C[dock_color_selected][doC]=my_yellow;
  FaderDockContains[lefaderacolorer][ledockacolorer][doC] =dock_color_buffer_C[dock_color_selected][doC];
 }
 }
}
 return(0);
}


// [color] Place le curseur de la roue (teinte) et le point du triangle (saturation / luminosite) sur la couleur
// r,g,b (0-255), SANS rien appliquer. Le triangle noir/blanc/teinte est un HSV exact : poids noir = 1-v,
// blanc = v(1-s), teinte = v*s -> le point montre exactement cette couleur. Gris (s=0) : teinte inchangee.
void trichro_show_rgb(int r, int g, int b)
{
    float h=0, s=0, v=0;
    rgb_to_hsv(r, g, b, &h, &s, &v);
    if(s>0.001f && v>0.001f)
    {
        angle_snap = h*3.14159265f/180.0f;
        vx = cos(angle_snap)*125;
        vy = sin(angle_snap)*125;
        position_curseur_hue_x = xtrichro_window+vx;
        position_curseur_hue_y = ytrichro_window+vy;
        hsv_to_rgb(h, 1.0f, 1.0f, &r_pick, &v_pick, &b_pick);
    }
    float wk=1.0f-v, ww=v*(1.0f-s), wh=v*s;
    picker_x = wk*vxd + ww*vxw + wh*vxh;
    picker_y = wk*vyd + ww*vyw + wh*vyh;
    stock_etat_picker_dans_dockcolor(dock_color_selected);
}

int report_gels_to_rvb_trichro(int manufacturer, int gel_position)
{

if (!index_use_transmission)
{
    my_red=rvb_of_gels[manufacturer][gel_position][0];
    my_green=rvb_of_gels[manufacturer][gel_position][1];
    my_blue=rvb_of_gels[manufacturer][gel_position][2];
}
else
{
    my_red=(int)((((float)rvb_of_gels[manufacturer][gel_position][0])/100)*gel_transimission[manufacturer][gel_position]);
    my_green=(int)((((float)rvb_of_gels[manufacturer][gel_position][1])/100)*gel_transimission[manufacturer][gel_position]);
    my_blue=(int)((((float)rvb_of_gels[manufacturer][gel_position][2])/100)*gel_transimission[manufacturer][gel_position]);
}
trichro_show_rgb(my_red, my_green, my_blue);   // [color] la roue et le triangle montrent la gelatine
do_colors();
if(trichro_target_devices) fxc_apply_rgb_to_selected(my_red, my_green, my_blue);   // [color]
sprintf(string_Last_Order,">>Gel list Called Position %d / ref %d",gel_position,refs_of_gels[manufacturer][gel_position]);
return(0);
}

// [color] la souris est-elle dans le triangle saturation / luminosite ?
static bool trichro_mouse_in_triangle()
{
float angle1=CounterClockWise(mouse_x,mouse_y,xtrichro_window+vxd, ytrichro_window+vyd,xtrichro_window+vxh, ytrichro_window+vyh) ; //Pa1-Pa2
float angle2=CounterClockWise(mouse_x,mouse_y,xtrichro_window+vxh, ytrichro_window+vyh,xtrichro_window+vxw, ytrichro_window+vyw);//Pa2 - Pa3
float angle3=CounterClockWise(mouse_x,mouse_y,xtrichro_window+vxw, ytrichro_window+vyw, xtrichro_window+vxd, ytrichro_window+vyd);//Pa3-Pa1
return (angle1*angle2*angle3)<=0
    && mouse_x>xtrichro_window+vxd && mouse_x<xtrichro_window+vxw && mouse_y>ytrichro_window+vyd && mouse_y<ytrichro_window+vyh;
}

int trichro_back_buffer(int xchroma, int ychroma, int rayon, int largeurchroma)//calcul et couleurs dans les 10eme de sec.
{
// coordonnees bitmap centr�es : le centre du bitmap correspond au centre de la fenetre
const int bmp_cx = bmp_buffer_trichro ? bmp_buffer_trichro->w / 2 : 157;
const int bmp_cy = bmp_buffer_trichro ? bmp_buffer_trichro->h / 2 : 275;

// [perf] la roue et le masque ne changent jamais : dessines UNE fois (avant : ~900 traits + disque a chaque image).
// Le triangle n'est redessine que quand la teinte change. Le buffer ne sert qu'a lire la couleur sous le curseur.
static bool wheel_drawn=false;
static int tri_r=-1, tri_g=-1, tri_b=-1;
if(!wheel_drawn && bmp_buffer_trichro)
{
clear_bitmap(bmp_buffer_trichro);
int coord[4];
for (hcl=0.0; hcl<360.0; hcl+=0.4)
{
     xcl = cos(hcl*PI/180.0)*(rayon+16);
	 ycl = sin(hcl*PI/180.0)*(rayon+16);
	 hsv_to_rgb(hcl, 1.0, 1.0, &rcl, &gcl, &bcl);
	 coord[0]=bmp_cx; coord[1]=bmp_cy; coord[2]=(int)(bmp_cx+xcl); coord[3]=(int)(bmp_cy+ycl);
     polygon(bmp_buffer_trichro, 2, coord, makecol(rcl,gcl,bcl));
}
circlefill(bmp_buffer_trichro, bmp_cx, bmp_cy, rayon-16, makecol(0,0,0));
wheel_drawn=true;
tri_r=-1;
}

// [color] SOURIS : la zone ou le clic a commence (roue OU triangle) garde la main jusqu'au relachement
// (avant : en glissant du triangle vers la roue, ou l'inverse, l'autre zone prenait le relais).
// Roue : angle calcule directement (avant : pas de 0,1 rad = ~6 degres -> teinte par a-coups).
{
static int  drag=0;            // 0 rien, 1 roue, 2 triangle, -1 clic ailleurs
static bool was_down=false;
static float last_angle=-1.0f;
static float last_px=-99999.0f, last_py=-99999.0f;
bool down = (mouse_b&1) && window_focus_id==902;
float mx=(float)(mouse_x-xtrichro_window), my=(float)(mouse_y-ytrichro_window);
if(!down) drag=0;
else if(!was_down)
{
    float d=sqrtf(mx*mx+my*my);
    if(d>=rayon-18 && d<=rayon+18) drag=1;
    else if(trichro_mouse_in_triangle()) drag=2;
    else drag=-1;
}
was_down=down;

if(drag==1)
{
   float a=atan2f(my,mx); if(a<0.0f) a+=2.0f*3.14159265f;
   if(fabsf(a-last_angle)>0.0005f)
   {
   last_angle=a;
   angle=a;
   vx = cos(angle)*rayon;
   vy = sin(angle)*rayon;
   angle_snap=angle;//angle rotation roue couleur
   position_curseur_hue_x= xtrichro_window+vx;//affichage
   position_curseur_hue_y=ytrichro_window+vy ;//affichage
   {float hue_deg=angle*(180.0f/3.14159265f); if(hue_deg<0.0f)hue_deg+=360.0f; hsv_to_rgb(hue_deg,1.0f,1.0f,&r_pick,&v_pick,&b_pick);}
   stock_etat_picker_dans_dockcolor(dock_color_selected);
   do_colors();//ventilation des niveaux pickés ainsi que distrib dans faders et docks
   midi_levels[497]=(int)(angle_snap/((PI*360) / (180*127)));
   if(midi_send_out[497]==1){index_send_midi_out[497]=1;}
   index_snap_color_wheel_levels=1;
   mouse_released=1;
   }
}
// [color] mode DEVICES, sans manipulation en cours : la roue suit la couleur du device selectionne
// (Control Fixtures, rappel de memoire...). Rien n'est applique : on montre seulement.
if(drag==0 && trichro_target_devices)
{
    int dr, dg, db;
    if(fxc_selected_device_rgb(&dr, &dg, &db) && (dr!=my_red || dg!=my_green || db!=my_blue))
    {
        my_red=dr; my_green=dg; my_blue=db;
        trichro_show_rgb(dr, dg, db);
    }
}
else if(drag==2 && trichro_mouse_in_triangle() && (mx!=last_px || my!=last_py))
{
last_px=mx; last_py=my;
picker_x=mx;
picker_y=my;
stock_etat_picker_dans_dockcolor(dock_color_selected);
do_colors();//ventilation des niveaux pickés ainsi que distrib dans faders et docks
index_snap_color_wheel_levels=1;
}
}

//attaque midi
if (miditable[0][497]==istyp && miditable[1][497]==ischan && miditable[2][497]==ispitch)
{
  angle_snap=((PI*360) / (180*127))*midi_levels[497];
  vx = cos(angle_snap)*125;
  vy = sin(angle_snap)*125;
  position_curseur_hue_x= xtrichro_window+vx;
  position_curseur_hue_y=ytrichro_window+vy ;
  {float hue_deg=angle_snap*(180.0f/3.14159265f); if(hue_deg<0.0f)hue_deg+=360.0f; hsv_to_rgb(hue_deg,1.0f,1.0f,&r_pick,&v_pick,&b_pick);}
  stock_etat_picker_dans_dockcolor(dock_color_selected);
  do_colors();//ventilation des niveaux pickés ainsi que distrib dans faders et docks
  if (midi_levels[497]!=previous_trichro_wheel)
  {
      index_snap_color_wheel_levels=1;
      previous_trichro_wheel=midi_levels[497];
  }
}
//triangle (redessine seulement si la teinte a change)
if(r_pick!=tri_r || v_pick!=tri_g || b_pick!=tri_b)
{
	V3D_f v1 =
	{
		(float)(bmp_cx+vxd), (float)(bmp_cy+vyd), 0,
		0., 0.,
		makecol(0, 0, 0) // black vertex
	};
	V3D_f v2 =
	{
		(float)(bmp_cx+vxw), (float)(bmp_cy+vyw), 0,
		0., 0.,
		makecol(255, 255, 255) // white vertex
	};
	V3D_f v3 =
	{
		(float)(bmp_cx+vxh), (float)(bmp_cy+vyh), 0,
		0., 0.,
		makecol(r_pick, v_pick, b_pick) // color vertex
	};
	triangle3d_f(bmp_buffer_trichro, POLYTYPE_GCOL, NULL, &v1, &v2, &v3);
	tri_r=r_pick; tri_g=v_pick; tri_b=b_pick;
}


if(   index_snap_color_wheel_levels==1)//take measurement on mouse or midi
{
if(getpixel(bmp_buffer_trichro,(int)(bmp_cx+picker_x),(int)(bmp_cy+picker_y))!=0)
{colorpicker=getpixel(bmp_buffer_trichro,(int)(bmp_cx+picker_x),(int)(bmp_cy+picker_y));}

my_red=getr(colorpicker);
my_green=getg(colorpicker);
my_blue=getb(colorpicker);

if (index_quadri==1)
{
   float hue, saturation, value;
   rgb_to_hsv(my_red, my_green, my_blue, &hue, &saturation, &value);
   //saturation: plus il y en a , moins de jaune il y a
   my_yellow=(int)(255-(255*saturation));
}
do_colors();//ventilation des niveaux pickés ainsi que distrib dans faders et docks
// [color] cible DEVICES : appliquer seulement sur une action reelle (souris, MIDI qui change) -- jamais a chaque image
if(trichro_target_devices) fxc_apply_rgb_to_selected(my_red, my_green, my_blue);
index_snap_color_wheel_levels=0;
}
return(0);
}


int show_who_is_in_dock_color(int dockCol, int couleur)
{
for (int co=1;co<513;co++)
{
show_who_is_in_FADER_DOCK[co]=dock_color_channels[dockCol][couleur][co];
}

return(0);
}

int do_logical_Interface_Trichromie(int xchroma, int ychroma, int rayon, int largeurchroma)
{

/////////////////[color] CIBLE : DOCKS / DEVICES////////////////////////////////
if(mouse_y>ychroma-224 && mouse_y<ychroma-198)   // [color] onglets en haut de la fenetre
{
if(mouse_x>xchroma-70 && mouse_x<xchroma+20 && trichro_target_devices)
{ trichro_target_devices=0; sprintf(string_Last_Order,">>Color : output to DOCKS (dimmers)"); mouse_released=1; }
else if(mouse_x>xchroma+24 && mouse_x<xchroma+124 && !trichro_target_devices)
{ trichro_target_devices=1; index_paste_on_the_fly=0; index_affect_color_to_dock=0;
  sprintf(string_Last_Order,">>Color : output to selected DEVICES"); mouse_released=1; }
}

/////////////////TRICHRO / QUADRI CHOOSE//////////////////////////////////////

if(!trichro_target_devices && mouse_x>xchroma-60 && mouse_x<xchroma+80 && mouse_y>ychroma-190 && mouse_y<ychroma-160)
{

if(index_quadri==0){index_quadri=1;dock_color_type[dock_color_selected]=1;}
else if(index_quadri==1){index_quadri=0;dock_color_type[dock_color_selected]=0;}
mouse_released=1;
}


//GEL LIST BUTTON
if(mouse_x>xchroma+90 && mouse_x<xchroma+150 && mouse_y>ychroma-185 && mouse_y<ychroma-165)
{
show_gel_list=toggle(show_gel_list);
mouse_released=1;
}

/////////////////////AFFECTATION ON / OFF AUX DOCKS FADERS///////////////////////////

if(!trichro_target_devices && mouse_x>xchroma+20 && mouse_x<xchroma+150 && mouse_y>ychroma+269 && mouse_y< ychroma+299)
{
if(index_affect_color_to_dock==0)
{
reset_index_actions();
reset_indexs_confirmation();
index_affect_color_to_dock=1;
}
else
{
reset_index_actions();
}
index_do_dock=index_affect_color_to_dock;
mouse_released=1;
}
/////////////////////////////////////////////////////////////////////////////////

//////////////////////ROUE DE COULEUR//////////////////////////////////////////////////////

//AFFECTATION MIDI
if( Midi_Faders_Affectation_Type!=0)//config midi
  {
  //midi report
  switch(miditable[0][497])
  {
  case 0: sprintf(thetypinfo,"Note");break;
  case 1: sprintf(thetypinfo,"Key On");break;
  case 2: sprintf(thetypinfo,"Key Off");break;
  case 4: sprintf(thetypinfo,"Ctrl Change");break;
  }
  sprintf(string_last_midi_id,"COLOR WHEEL FADER is Ch: %d Pitch: %d Typ: %s" , miditable[1][497],miditable[2][497],thetypinfo);

  if(mouse_x>xchroma-140 && mouse_x<xchroma+140 && mouse_y>ychroma-140 && mouse_y<ychroma+140)
  {
    attribute_midi_solo_affectation(497,Midi_Faders_Affectation_Mode);
    mouse_released=1;
   }
}


/////////////////////DOCKING DES COULEURS////////////////////////////////////////
if(!trichro_target_devices)   // [color] boites R V B J : gradateurs seulement
{
//emplacement des box pour actions de storage RVB sur 6 presets

//affectation des circuits aux RVB Y

if(mouse_y>ychroma+165 && mouse_y<ychroma+185)
{
if(mouse_x> xchroma-130 && mouse_x< xchroma-80 )//RED
{
if (index_inspekt==1){show_who_is_in_dock_color(dock_color_selected,0);}
couleur_to_affect=0;
bool there_is_asel_chan=0;

if (!index_paste_on_the_fly)
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1)
{there_is_asel_chan=1;break;}
}

if(there_is_asel_chan==1 && (index_do_dock==1|| index_do_modify==1 || index_do_report==1))
{index_do_affect_color_trichro=1;index_ask_confirm=1;}

else {index_do_affect_color_trichro=0;index_ask_confirm=0;sprintf(string_Last_Order,"No channel selected to store as color");}
}
else
{
if(index_blind==0)
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferSaisie[p]=wc::dmx8_to_lvl(my_red);}
}
}
else
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferBlind[p]=wc::dmx8_to_lvl(my_red);}
}
}
sprintf(string_Last_Order,"Pasted On the Fly RED result");
}
mouse_released=1;
}

else if (mouse_x> xchroma-65 && mouse_x< xchroma-15 )//GREEN
{
if (index_inspekt==1){show_who_is_in_dock_color(dock_color_selected,1);}
couleur_to_affect=1;
bool there_is_asel_chan=0;
if (!index_paste_on_the_fly)
{
for(int p=1;p<513;p++)
{if(Selected_Channel[p]==1){there_is_asel_chan=1;break;}}
if(there_is_asel_chan==1 && (index_do_dock==1|| index_do_modify==1 || index_do_report==1))
{index_do_affect_color_trichro=1;index_ask_confirm=1;}
else {sprintf(string_Last_Order,"No channel selected to store as color");}
}
else
{
if(index_blind==0)
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferSaisie[p]=wc::dmx8_to_lvl(my_green);}
}
}
else
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferBlind[p]=wc::dmx8_to_lvl(my_green);}
}
}
sprintf(string_Last_Order,"Pasted On the Fly GREEN result");
}
mouse_released=1;
}

else if (mouse_x> xchroma && mouse_x< xchroma+50 )//BLUE
{
if (index_inspekt==1){show_who_is_in_dock_color(dock_color_selected,2);}

couleur_to_affect=2;
bool there_is_asel_chan=0;
if (!index_paste_on_the_fly)
{
for(int p=1;p<513;p++)
{if(Selected_Channel[p]==1){there_is_asel_chan=1;break;}}
if(there_is_asel_chan==1 && (index_do_dock==1|| index_do_modify==1 || index_do_report==1)){index_do_affect_color_trichro=1;index_ask_confirm=1;}
else {sprintf(string_Last_Order,"No channel selected to store as color");}
}
else
{
if(index_blind==0)
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferSaisie[p]=wc::dmx8_to_lvl(my_blue);}
}
}
else
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferBlind[p]=wc::dmx8_to_lvl(my_blue);}
}
}
sprintf(string_Last_Order,"Pasted On the Fly BLUE result");
}
mouse_released=1;
}

else if (index_quadri==1 && mouse_x> xchroma+65 && mouse_x< xchroma+115 )//YELLOW (quadrichromie seulement : masque sinon)
{
if (index_inspekt==1){show_who_is_in_dock_color(dock_color_selected,3);}
couleur_to_affect=3;
bool there_is_asel_chan=0;
if (!index_paste_on_the_fly)
{
for(int p=1;p<513;p++)
{if(Selected_Channel[p]==1){there_is_asel_chan=1;break;}}
if(there_is_asel_chan==1&& (index_do_dock==1|| index_do_modify==1 || index_do_report==1)){index_do_affect_color_trichro=1;index_ask_confirm=1;}
else {sprintf(string_Last_Order,"No channel selected to store as color");}
}
else
{
if(index_blind==0)
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferSaisie[p]=wc::dmx8_to_lvl(my_yellow);}
}
}
else
{
for(int p=1;p<513;p++)
{
if(Selected_Channel[p]==1){bufferBlind[p]=wc::dmx8_to_lvl(my_yellow);}
}
}
sprintf(string_Last_Order,"Pasted On the Fly YELLOW result");
}
mouse_released=1;
}
}


//midi out de la roue

if(mouse_x> xchroma+140-10 && mouse_x< xchroma+140+10 && mouse_y>ychroma+110-10 && mouse_y<ychroma+110+10)
{

  if(midi_send_out[497]==0){midi_send_out[497]=1; }
  else if(midi_send_out[497]==1){midi_send_out[497]=0; }
  mouse_released=1;
  }

}   // [color] fin boites R V B J
raccrochage_midi_logical_circulaire (xchroma-6, ychroma, 497, 125, 125);



if(!trichro_target_devices)   // [color] color presets + paste on the fly : gradateurs seulement
{
//premiere rangee de dock colors

for (int dock_color=0;dock_color<4;dock_color++)
{
if(mouse_x>xchroma-130+(65*dock_color) && mouse_x<xchroma-80+(65*dock_color) && mouse_y>ychroma+209 && mouse_y<ychroma+229)
{
if( Midi_Faders_Affectation_Type!=0)
{
if(dock_color==0 && Midi_Faders_Affectation_Type==2)
{attribute_midi_to_control(949,Midi_Faders_Affectation_Type,Midi_Faders_Affectation_Mode);}
else{attribute_midi_solo_affectation(949+dock_color, Midi_Faders_Affectation_Mode);}
}
else
{
dock_color_selected=dock_color;
load_etat_picker_dans_dockcolor(dock_color_selected);
sprintf(string_Last_Order,">>Dock Color Selected %d",(dock_color_selected+1));
mouse_released=1;
}
}
}
//deuxième rangee de dockcolors
for (int dock_colortwo=0;dock_colortwo<4;dock_colortwo++)
{
if(mouse_x>xchroma-130+(65*dock_colortwo) && mouse_x<xchroma-80+(65*dock_colortwo) && mouse_y>ychroma+235 && mouse_y<ychroma+255)
{
if(Midi_Faders_Affectation_Type!=0)
{
attribute_midi_solo_affectation(949+(dock_colortwo+4), Midi_Faders_Affectation_Mode);
}
else
{
dock_color_selected=dock_colortwo+4;
load_etat_picker_dans_dockcolor(dock_color_selected);
sprintf(string_Last_Order,">>Dock Color Selected %d",dock_color_selected+1);
mouse_released=1;
}
}
}

//PASTE ON THE FLY
if(mouse_x>xchroma-150 && mouse_x<xchroma-20 && mouse_y>ychroma+269 && mouse_y< ychroma+299)
{
if(mouse_b&1 &&  mouse_released==0 && window_focus_id==902)
{
index_paste_on_the_fly=toggle(index_paste_on_the_fly);
mouse_released=1;
}
}

}   // [color] fin color presets

//GEL LIST
if(show_gel_list==1)
{

if(mouse_x>xchroma+180 && mouse_x<xchroma+250 && mouse_y>ychroma-215 && mouse_y<ychroma-195)
{
index_gel_type_selected++;
if(index_gel_type_selected>3)index_gel_type_selected=0;
mouse_released=1;
}
//numeric or designer list
if(mouse_x>xchroma+260 && mouse_x<xchroma+330 && mouse_y>ychroma-215 && mouse_y<ychroma-195)
{
show_designer_list=toggle(show_designer_list);
if (!show_designer_list)
{
load_gel_list_numerical();
}
else
{
load_gel_list_designer();
}
mouse_released=1;
}

//saisie d une ref de gelat
if(mouse_x>xchroma+340 && mouse_x<xchroma+390 && mouse_y>ychroma-215 && mouse_y<ychroma-195)
{
call_ref_number=atoi(numeric);
mouse_released=1;
if(call_ref_number<10000 && call_ref_number!=0)
{

//repositionnemennt de la liste
for (int i=0;i<10000;i++)
{
if(refs_of_gels[index_gel_type_selected][i]==call_ref_number )
{
gel_position[index_gel_type_selected]=i;
report_gels_to_rvb_trichro(index_gel_type_selected,gel_position[index_gel_type_selected]);
break;
}
}
reset_numeric_entry();
}

}
//Transmission calculation
if(mouse_x>xchroma+510 && mouse_x<xchroma+550 && mouse_y>ychroma-215 && mouse_y<ychroma-195)
{
index_use_transmission=toggle(index_use_transmission);
mouse_released=1;
}

//sélection gel
for(int i=0;i<30;i++)
{
if( gel_position[index_gel_type_selected]+i < nb_gels[index_gel_type_selected]   // [color] pas de clic sous la fin de liste
 && mouse_x>xchroma+175 && mouse_x<xchroma+505 && mouse_y>ychroma-180+(i*16)   /* [color] jusqu'au carre de couleur inclus */ && mouse_y<ychroma-164+(i*16) )
{
call_ref_number=refs_of_gels[index_gel_type_selected][gel_position[index_gel_type_selected]+i];
report_gels_to_rvb_trichro(index_gel_type_selected,gel_position[index_gel_type_selected]+i);
mouse_released=1;
}
}
//fin gel list
}


return(0);
}
/////////////////////////////////////////////////////////////////


