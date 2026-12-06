#include "wc_tus.h"
#include "wizard.h"
#include "wizard_operations.h"
#include "fixturectl_visu.h"   // [devices] attributs des fixtures (Wizard CH)
#include "wc_scrollbar.h"      // ascenseur commun (listes Selected / To Channels)

// Nombre de lignes remplies d'une liste de circuits du Wizard (show_buff_wizIN / OUT, 36 lignes max).
static int wizard_list_lines(char buf[37][73])
{
    int n=0;
    for(int ly=0;ly<36;ly++){ if(buf[ly][0]!='\0'){ n=ly+1; } }
    return n;
}

//////////////WIZARD /////////////////////////
int Xwizard = 100;
int Ywizard = 100;
bool index_show_wizard_window = 0;
bool index_over_wizard_window = 0;
bool index_click_move_wizardwindow = 0;
bool index_wizard_ch_mode = 1;
//////////////WIZARD CH/////////////////////////
int wizard_action = 0; // 0 Set at level / 1 Add / 2 Reduce / 3 exchange
bool wizard_amplitude_is_global = 1;
int wizard_level_is = 5;
int wizard_from_mem = 0;
int wizard_to_mem = 0;
int number_inchannels = 0;
int number_outchannels = 0;
bool index_do_wizard_ch = 0;
bool wizard_buffer_in[514];
char tmp_wizbuffer[2160];
char show_buff_wizIN[37][73];
int position_ligne_wizard_in = 0;
bool wizard_buffer_out[514];
char show_buff_wizOUT[37][73];
int position_ligne_wizard_out = 0;
bool wizard_in_scroll_dragging = 0;    // [ascenseur] glisser du pouce (remis a 0 au relachement, MAIN.cpp)
bool wizard_out_scroll_dragging = 0;
static int wizard_in_scroll_start_y = 0, wizard_in_scroll_start_pos = 0;
static int wizard_out_scroll_start_y = 0, wizard_out_scroll_start_pos = 0;
char wizard_attr_key[24] = {0};   // [devices] "" = Intensity
////////////WIZARD MEM//////////////////////////
int wizard_action_mem = 0;
int position_ligne_wizard_mem = 0;
bool index_do_wizard_mem = 0;
int nbre_de_mems_manipulees = 0;
int mode_rebuild = 0; // 0 digit 1 unit 2 dizaines
int variable_wizard_mem = 0;
bool Wiz_MemoiresExistantes[10000];
unsigned short Wiz_Memoires[10000][514];// [mem16] presse-papier wizard en 16 bit (RAM, non sauve)
unsigned short Wiz_Memoires_devval[10000][514];// [devices] presse-papier wizard des attributs de fixtures (RAM, non sauve)
float Wiz_Times_Memoires[10000][4];
bool Wiz_Links_Memoires[10000];
int Wiz_Banger_Memoire[10000];
char Wiz_descriptif_memoires[10000][50];
char Wiz_annotation_memoires[10000][50];
bool MemoiresDetruites[10000];
bool index_wizard_do_reload_from_disk = 0;
bool index_wizard_do_undo = 0;
bool wizard_undo_available = 0;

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

* \file wizard.cpp
* \brief {GUI fonctions for wizard }
* \author Christoph Guillermet
* \version {0.8.6.3}
* \date {12/02/2015}

 White Cat {- categorie} {- sous categorie {- sous categorie}}

*   GUI fonctions pour la fenêtre wizard, il s'agit d'un outil permettant de faire des changement, copier coler, changement d'etat etc.. dans toutes les mémoires de la conduite ou partielement
*
*   GUI fonctions for the wizard window, a tool to change parameter easly in all memories or group of memories
*
**/


int clear_wizard_store_ch_in()
{
// [fix] tout a zero (avant : espaces SANS fin de chaine -> lignes lues hors tableau,
// et l ascenseur comptait 36 lignes "remplies")
memset(tmp_wizbuffer, 0, sizeof(tmp_wizbuffer));
memset(show_buff_wizIN, 0, sizeof(show_buff_wizIN));
for (int w=1;w<513;w++)
{
wizard_buffer_in[w]=0;
}
number_inchannels=0;
position_ligne_wizard_in=0;   // [fix] etait position_ligne_wizard_out=1
index_main_clear=0;
return(0);
}

int clear_wizard_store_ch_out()
{
// [fix] tout a zero (avant : espaces SANS fin de chaine -> lignes lues hors tableau,
// et l ascenseur comptait 36 lignes "remplies")
memset(tmp_wizbuffer, 0, sizeof(tmp_wizbuffer));
memset(show_buff_wizOUT, 0, sizeof(show_buff_wizOUT));
for (int w=1;w<513;w++)
{
wizard_buffer_out[w]=0;
}
number_outchannels=0;
position_ligne_wizard_out=0;
return(0);
}

int wizard_store_channel_in()
{
number_inchannels=0;
clear_wizard_store_ch_in();

memset(tmp_wizbuffer, 0, sizeof(tmp_wizbuffer));   // [fix] vider TOUT le tampon (restes d une selection plus longue)


for (int w=1;w<513;w++)
{
wizard_buffer_in[w]=Selected_Channel[w];
}

char tmpw[6];
for (int w=1;w<513;w++)
{
if(wizard_buffer_in[w]==1)
{
sprintf(tmpw,"%d-", w);
strcat(tmp_wizbuffer, tmpw);
number_inchannels++;
}
}

{ // [fix] decoupe en lignes de 71 car. SANS lire au-dela du texte (tmp_wizbuffer = 2160 car. < 36x71 :
  // les dernieres lignes lisaient hors tampon -> rectangles parasites en bas de liste)
int _len=(int)strlen(tmp_wizbuffer);
for (int ly=0;ly<36;ly++)
{
memset(show_buff_wizIN[ly], 0, sizeof(show_buff_wizIN[ly]));
for (int by=0;by<71 && (ly*71)+by<_len;by++)
{
show_buff_wizIN[ly][by]=tmp_wizbuffer[(ly*71)+by];
}
}
}

for (int ci=1;ci<514;ci++)
{Selected_Channel[ci]=0;}

last_ch_selected=0;
index_level_attribue=0;

index_do_dock=0;
return(0);
}

int wizard_store_channel_out()
{
number_outchannels=0;
clear_wizard_store_ch_out();
for (int w=1;w<513;w++)
{
wizard_buffer_out[w]=Selected_Channel[w];
}
memset(tmp_wizbuffer, 0, sizeof(tmp_wizbuffer));   // [fix] vider TOUT le tampon (restes d une selection plus longue)
char tmpw[6];
for (int w=1;w<513;w++)
{
if(wizard_buffer_out[w]==1)
{
sprintf(tmpw,"%d-", w);
strcat(tmp_wizbuffer, tmpw);
number_outchannels++;
}
}

{ // [fix] decoupe en lignes de 71 car. SANS lire au-dela du texte (tmp_wizbuffer = 2160 car. < 36x71 :
  // les dernieres lignes lisaient hors tampon -> rectangles parasites en bas de liste)
int _len=(int)strlen(tmp_wizbuffer);
for (int ly=0;ly<36;ly++)
{
memset(show_buff_wizOUT[ly], 0, sizeof(show_buff_wizOUT[ly]));
for (int by=0;by<71 && (ly*71)+by<_len;by++)
{
show_buff_wizOUT[ly][by]=tmp_wizbuffer[(ly*71)+by];
}
}
}

for (int ci=1;ci<513;ci++)
{Selected_Channel[ci]=0;}
last_ch_selected=0;
index_level_attribue=0;

index_do_dock=0;
return(0);
}




int Box_mem_to_mem(int xb, int yb)
{

///////////////SUR TOUTE LA CONDUITE OU DE MEM A MEM //////////////////////////

Rect Allmem(Vec2D((xb+270),(yb+170)), Vec2D( 50,20));
Allmem.SetRoundness(7.5);
Allmem.SetLineWidth(epaisseur_bordure_fenetre);
Allmem.Draw(CouleurFond.WithAlpha(0.5));
petitchiffre.Print("On ALL the memories",xb+325,yb+180);

Rect Frommem(Vec2D((xb+270),(yb+205)), Vec2D( 50,20));
Frommem.SetRoundness(7.5);
Frommem.SetLineWidth(epaisseur_bordure_fenetre);
Frommem.Draw(CouleurFond.WithAlpha(0.5));
petitchiffre.Print("From memory",xb+325,yb+220);
petitchiffre.Print("To memory",xb+325,yb+255);


if (!wizard_amplitude_is_global)
{
Frommem.Draw(CouleurFader);
}
else
{
Allmem.Draw(CouleurFader);
}

if(window_focus_id==W_WIZARD && mouse_x>xb+270 && mouse_x<xb+320 )
{
if(mouse_y>yb+170 && mouse_y<yb+190)//wizard global
{
if(mouse_button==1 && mouse_released==0)
{
wizard_amplitude_is_global=1;
bool firstmem=0;
for(int m=0;m<10000;m++)
{
if(MemoiresExistantes[m]==1 && firstmem==0)
{
firstmem=1;
wizard_from_mem=m;
}
if(MemoiresExistantes[m]==1 && firstmem!=0)
{
wizard_to_mem=m;
}
}
wizard_calcul_nbre_de_mem();
mouse_released=0;
}
}
if(mouse_y>yb+205 && mouse_y<yb+225 && window_focus_id==921)//wizard mem to mem
{
if(mouse_button==1 && mouse_released==0)
{
wizard_amplitude_is_global=0;
wizard_calcul_nbre_de_mem();
mouse_released=0;
}
}
}

//FROM TO
char mem_wiz_tmp[7];

Rect wiz_fromMem(Vec2D(xb+410,yb+200), Vec2D( 60,30));
wiz_fromMem.SetRoundness(7.5);
wiz_fromMem.Draw(CouleurFond.WithAlpha(0.5));

sprintf(mem_wiz_tmp,"%d.%d",wizard_from_mem/10,wizard_from_mem%10);
petitchiffre.Print(mem_wiz_tmp,xb+425,yb+220);

Rect wiz_toMem(Vec2D(xb+410,yb+235), Vec2D( 60,30));
wiz_toMem.SetRoundness(7.5);
wiz_toMem.Draw(CouleurFond.WithAlpha(0.5));

sprintf(mem_wiz_tmp,"%d.%d",wizard_to_mem/10,wizard_to_mem%10);
petitchiffre.Print(mem_wiz_tmp,xb+425,yb+255);


if(wizard_amplitude_is_global==0)
{
if(window_focus_id==W_WIZARD && mouse_x>xb+410 && mouse_x<xb+470 )
{
//from
if( mouse_y>yb+200 && mouse_y<yb+230)
{
wiz_fromMem.DrawOutline(CouleurLigne);

if(mouse_button==1 && mouse_released==0)
{
int tempentry=(int)(10*atof(numeric));
reset_numeric_entry();
if(tempentry>=0.0 && tempentry<10000)
{
wizard_from_mem=tempentry;
wizard_calcul_nbre_de_mem();
}
else {sprintf(string_Last_Order,">>Wrong entry : a Mem is from 0.0 to 999.9!");}
mouse_released=1;
}
}
//to
if( mouse_y>yb+235 && mouse_y<yb+265 && window_focus_id==921)
{
wiz_toMem.DrawOutline(CouleurLigne);

if(mouse_button==1 && mouse_released==0)
{
int tempentry=(int)(10*atof(numeric));
reset_numeric_entry();
if(tempentry>=0.0 && tempentry<10000)
{
wizard_to_mem=tempentry;
wizard_calcul_nbre_de_mem();
}
else {sprintf(string_Last_Order,">>Wrong entry : a Mem is from 0.0 to 999.9!");}
mouse_released=1;
}
}
}
}
 return(0);
}

int fenetre_wizard(int xb,int yb)
{

Rect wiz_backg(Vec2D(xb,yb), Vec2D( 480,420));
wiz_backg.SetRoundness(15);
wiz_backg.SetLineWidth(epaisseur_bordure_fenetre);
wiz_backg.Draw(CouleurBleuProcedure);
if(window_focus_id==921)
{
wiz_backg.DrawOutline(CouleurFader);
}
else
{
 wiz_backg.DrawOutline(CouleurLigne);
}

/////////////////////////////////////////////////////////
Rect wiz_ch2(Vec2D(xb+10,(yb+270)), Vec2D( 460,100));
wiz_ch2.SetRoundness(15);
wiz_ch2.Draw(CouleurFond.WithAlpha(0.5));
///////////////////////////////////////////////////////////////////////////////

Rect wiz_mode(Vec2D(xb+105,yb+3), Vec2D( 130,30));
wiz_mode.SetRoundness(15);
wiz_mode.SetLineWidth(epaisseur_ligne_fader);

if(window_focus_id==W_WIZARD && mouse_x>xb+105 && mouse_x<xb+235 && mouse_y>yb+3 && mouse_y<yb+33)
{
 wiz_mode.Draw(CouleurFader);
if(mouse_button==1 && mouse_released==0)
{
 index_wizard_ch_mode=toggle(index_wizard_ch_mode);
 mouse_released=1;
}
}
wiz_mode.DrawOutline(CouleurLigne);

if(index_wizard_ch_mode==0)
{
//wizard mem
neuro.Print( "Wizard MEM",(xb+110), (yb+25));
///////MEM TO MEM////////////////////////////////////////////////////////////
Box_mem_to_mem(xb,yb-110);
char templim[32];

for (int li=0;li<7;li++)
{
    Rect domact(Vec2D((xb+20),(yb+60+(li*30))), Vec2D( 50,20));
    domact.SetRoundness(7.5);
    domact.Draw(CouleurFond.WithAlpha(0.5));
    if(window_focus_id==W_WIZARD && mouse_x>xb+20 && mouse_x<xb+70 && mouse_y>yb+60+(li*30) && mouse_y<yb+80+(li*30) )
    {
                     if(mouse_button==1 && mouse_released==0)
                     {
                     wizard_action_mem=li;
                     mouse_released=1;
                     }
    }
if(wizard_action_mem==li){domact.Draw(CouleurFader); }

switch (li)
{
case 0:
     sprintf(templim,"Rebuild Numerical Order ");
break;
case 1:
     sprintf(templim,"Insert Memories");
break;
case 2:
     sprintf(templim,"Delete Memories");
break;
case 3:
     sprintf(templim,"Move memories");
break;
case 4:
     sprintf(templim,"Inspect a deleted Memory");
break;
case 5:
     sprintf(templim,"Restore deleted Memories");
break;
case 6:
     sprintf(templim,"Reset to default Time");
break;
}
petitchiffre.Print(templim,xb+80,yb+75+(li*30));
}


char tmp_str_m[36];
sprintf(tmp_str_m,"Number of memories: %d",nbre_de_mems_manipulees);
petitchiffre.Print(tmp_str_m,xb+270,yb+30);
////LES OPTIONS


switch(wizard_action_mem)
{
case 0://REBUILD
     petitchiffre.Print("Rebuild Mode:", xb+270 , yb+180);
     Line(Vec2D( xb+270 , yb+190),Vec2D( xb+370 , yb+190)).Draw(CouleurLigne);
     for(int mod=0;mod<3;mod++)
     {
     Rect choose_mode_rebuild(Vec2D((xb+300),(yb+200+(wizard_action_mem*30)+(mod*20))), Vec2D( 30,15));
     choose_mode_rebuild.SetRoundness(5);
     choose_mode_rebuild.SetLineWidth(epaisseur_ligne_fader);
     choose_mode_rebuild.Draw(CouleurFond.WithAlpha(0.5));
     switch (mod)
     {
     case 0:
     petitchiffre.Print("0.2 /0.3 / 0.4 ...", xb+360 , yb+210+(wizard_action_mem*30)+(mod*20));
     break;
     case 1:
     petitchiffre.Print("2 /3 /4 ...", xb+360 , yb+210+(wizard_action_mem*30)+(mod*20));
     break;
     case 2:
     petitchiffre.Print("20 /30 /40 ...", xb+360 , yb+210+(wizard_action_mem*30)+(mod*20));
     break;
     }
     if(mod==mode_rebuild){choose_mode_rebuild.DrawOutline(CouleurLevel); }
     if(window_focus_id==W_WIZARD &&mouse_x>xb+300 && mouse_x<xb+330 && mouse_y> yb+200+(wizard_action_mem*30)+(mod*20) && mouse_y<yb+215+(wizard_action_mem*30)+(mod*20))
     {
     //sab 02/03/2014 IMPACT if(mouse_button=1 && mouse_released==0)
     if(mouse_button==1 && mouse_released==0)
     {
     mode_rebuild=mod;
     mouse_released=1;
     }
     }
     }
break;
case 1://INSERT MEMS
petitchiffre.Print("Number of Memories to insert", xb+270 , yb+180);
     Line(Vec2D( xb+270 , yb+190),Vec2D( xb+370 , yb+190)).Draw(CouleurLigne);
break;
case 3://deplacer
petitchiffre.Print("Move to place:", xb+270 , yb+180);
Line(Vec2D( xb+270 , yb+190),Vec2D( xb+370 , yb+190)).Draw(CouleurLigne);
break;
case 4://inspection
petitchiffre.Print("Mem to inspekt:", xb+270 , yb+180);
Line(Vec2D( xb+270 , yb+190),Vec2D( xb+370 , yb+190)).Draw(CouleurLigne);
petitchiffre.Print("Mem contains  :",(xb+20), (yb+285));
for(int ly=0;ly<5;ly++)
{
petitpetitchiffre.Print(show_buff_wizOUT[ly+position_ligne_wizard_out],(xb+30), (yb+300)+(ly*15));
}
break;
default:
break;
}
//variable generale de manipulation : 1=Insert nombre de memoires  3= move memories to position  4= inspektion mem detruite
if(wizard_action_mem==1 || wizard_action_mem==3 || wizard_action_mem==4)
{
     Rect act_mem(Vec2D((xb+410),(yb+190)), Vec2D( 60,30));
     act_mem.SetRoundness(5);
     act_mem.SetLineWidth(epaisseur_ligne_fader);
     act_mem.Draw(CouleurFond.WithAlpha(0.5));

     if(window_focus_id==W_WIZARD && mouse_x> xb+410 && mouse_x<xb+470 && mouse_y> yb+190 && mouse_y<yb+210)
     {
     act_mem.DrawOutline(CouleurLevel);
     if(mouse_button==1 && mouse_released==0)
     {
     variable_wizard_mem=(int)(atof(numeric)*10);
     reset_numeric_entry();
     mouse_released=1;
     }
     }
     char tmp_sh_m[8];
     sprintf(tmp_sh_m,"%d.%d",variable_wizard_mem/10,variable_wizard_mem%10);
     petitchiffre.Print(tmp_sh_m,  xb+430, yb+ 210);
}

//fin mems
}

///////////////WIZARD CHANNEL PAGE///////////////////////////////////////////////
else if(index_wizard_ch_mode==1)
{
//wizard chann
neuro.Print( " Wizard  CH",(xb+110), (yb+25));
//
Rect detect_ch(Vec2D(xb+415,yb+10), Vec2D( 50,20));
detect_ch.SetRoundness(6);
detect_ch.Draw(CouleurFond.WithAlpha(0.5));
detect_ch.DrawOutline(CouleurBlanc.WithAlpha(0.5));
petitchiffre.Print("Select unused Channels",(xb+260), (yb+25));
if(window_focus_id==W_WIZARD  && mouse_x>xb+415 && mouse_x<xb+465 && mouse_y>yb+10 && mouse_y<yb+30 && mouse_released==0)
{
detect_ch.Draw(CouleurFader);
if(mouse_button==1 && mouse_released==0)
{
for (int l=1; l<514; l++)
{
     Selected_Channel[l]=0;
}

wizard_detect_unused_channels(wizard_from_mem, wizard_to_mem);
mouse_released=1;
}
}


///////MEM TO MEM////////////////////////////////////////////////////////////
Box_mem_to_mem(xb,yb);
//SELECTED CHANNEL BOX
Rect wiz_ch(Vec2D(xb+10,yb+40), Vec2D( 460,100));
wiz_ch.SetRoundness(15);
wiz_ch.Draw(CouleurFond.WithAlpha(0.5));
petitchiffre.Print("Selected Channels:",(xb+20), (yb+55));
petitchiffre.Print(ol::ToString(number_inchannels),(xb+20)+petitchiffre.TextWidth("Selected Channels: "), (yb+55));
for(int ly=0;ly<5;ly++)
{
petitpetitchiffre.Print(show_buff_wizIN[ly+position_ligne_wizard_in],(xb+30), (yb+75)+(ly*15));
}
if(window_focus_id==W_WIZARD &&(index_do_dock==1 || index_main_clear==1 ) && mouse_x>xb+10 && mouse_x<xb+470 && mouse_y>yb+40 && mouse_y<yb+140 )
{
wiz_ch.DrawOutline(CouleurBlind);
if(mouse_button==1 && mouse_released==0)
{
if(index_do_dock==1)
{
wizard_store_channel_in();
}
else if(index_main_clear==1)
{
clear_wizard_store_ch_in();   index_main_clear=0;
}
mouse_released=1;
}
}
//////////////////ASCENSEUR SELECTED CHANNELS (remplace les ronds +/-)/////////////////////
{
static int wiz_in_last_z = 0;
int tot=wizard_list_lines(show_buff_wizIN);
wc_scrollbar_wheel(W_WIZARD, xb+10, yb+40, 460, 100, &position_ligne_wizard_in, tot, 5, &wiz_in_last_z);
wc_scrollbar_logic(W_WIZARD, xb+452, yb+48, 86, &position_ligne_wizard_in, tot, 5,
                   &wizard_in_scroll_dragging, &wizard_in_scroll_start_y, &wizard_in_scroll_start_pos);
wc_scrollbar_draw(xb+452, yb+48, 86, position_ligne_wizard_in, tot, 5, wizard_in_scroll_dragging);
}

//EXHCAHNGE BOX////////////////////////////////////////////////////////////////
if(wizard_action==3 || wizard_action==4)
{

{ //////////////////ASCENSEUR TO CHANNELS/////////////////////
static int wiz_out_last_z = 0;
int tot=wizard_list_lines(show_buff_wizOUT);
wc_scrollbar_wheel(W_WIZARD, xb+10, yb+270, 460, 100, &position_ligne_wizard_out, tot, 5, &wiz_out_last_z);
wc_scrollbar_logic(W_WIZARD, xb+452, yb+278, 86, &position_ligne_wizard_out, tot, 5,
                   &wizard_out_scroll_dragging, &wizard_out_scroll_start_y, &wizard_out_scroll_start_pos);
wc_scrollbar_draw(xb+452, yb+278, 86, position_ligne_wizard_out, tot, 5, wizard_out_scroll_dragging);
}
petitchiffre.Print("To Channels:",(xb+20), (yb+285));
petitchiffre.Print(ol::ToString(number_outchannels),(xb+20)+petitchiffre.TextWidth("To Channels: "), (yb+285));
for(int ly=0;ly<5;ly++)
{
petitpetitchiffre.Print(show_buff_wizOUT[ly+position_ligne_wizard_out],(xb+30), (yb+300)+(ly*15));
}
if(window_focus_id==W_WIZARD && (index_do_dock==1 || index_main_clear==1) && mouse_x>xb+10 && mouse_x<xb+470 && mouse_y>yb+270 && mouse_y<yb+370 )
{
wiz_ch2.DrawOutline(CouleurBlind);
if(mouse_button==1 && mouse_released==0)
{
 if(index_do_dock==1)
{
wizard_store_channel_out();
}
else if(index_main_clear==1)
{
 clear_wizard_store_ch_out();    index_main_clear=0;
}
mouse_released=1;
}
}


//warning
if(wizard_action==3 && number_inchannels!=number_outchannels && number_outchannels!=0 && number_inchannels!=0  )
{
 Rect avertissement(Vec2D((xb+180), yb),Vec2D(300,40));
 avertissement.SetRoundness(7.5);
 avertissement.Draw(CouleurBlind.WithAlpha(alpha_blinker));
 petitpetitchiffre.Print("Number of channels are different: all exchanged chan. ",(xb+185), (yb+15));
 petitpetitchiffre.Print("will be set at last chan. level in selection !",(xb+185),(yb+35));

}
}



//////////////////////ACTIONS TYPE//////////////////////////////////////////////


char templi[24];
for (int li=0;li<4;li++)
{
Rect doact(Vec2D((xb+20),(yb+150+(li*30))), Vec2D( 50,20));
doact.SetRoundness(7.5);
doact.Draw(CouleurFond.WithAlpha(0.5));
if(window_focus_id==W_WIZARD && mouse_x>xb+20 && mouse_x<xb+70 && mouse_y>yb+150+(li*30) && mouse_y<yb+170+(li*30) )
{
if(mouse_button==1 && mouse_released==0)
{
wizard_action=li;
mouse_released=1;
}
}
if(wizard_action==li){doact.Draw(CouleurFader); }
switch (li)
{
case 0:
sprintf(templi,"Set at");
break;
case 1:
sprintf(templi,"Add from");
break;
case 2:
sprintf(templi,"Reduce from");
break;
case 3:
sprintf(templi,"Replace");
break;
}
petitchiffre.Print(templi,xb+80,yb+165+(li*30));
}

//horizontales
Line(Vec2D(xb+150,yb+165),Vec2D(xb+220,yb+165)).Draw(CouleurLigne);
Line(Vec2D(xb+160,yb+195),Vec2D(xb+190,yb+195)).Draw(CouleurLigne);
Line(Vec2D(xb+180,yb+225),Vec2D(xb+220,yb+225)).Draw(CouleurLigne);
//verticales
Line(Vec2D(xb+220,yb+165),Vec2D(xb+220,yb+180)).Draw(CouleurLigne);
Line(Vec2D(xb+220,yb+225),Vec2D(xb+220,yb+210)).Draw(CouleurLigne);


////////////LEVEL BOX//////////////////////////////////////////////////////////

Rect levlTo(Vec2D((xb+190),(yb+180)), Vec2D( 60,30));
levlTo.SetRoundness(7.5);
levlTo.Draw(CouleurFond.WithAlpha(0.5));

if(window_focus_id==W_WIZARD && mouse_x>xb+190 && mouse_x<xb+250 && mouse_y>yb+180 && mouse_y<yb+210)
{
levlTo.DrawOutline(CouleurLigne);
if(mouse_button==1 && mouse_released==0)
{
wizard_level_is=atoi(numeric);
mouse_released=1;
reset_numeric_entry();
if (!dmx_view)
{
if(wizard_level_is>100){wizard_level_is=100;}
else if (wizard_level_is<0){wizard_level_is=0;}
}
else
{
if(wizard_level_is>255){wizard_level_is=255;}
else if (wizard_level_is<0){wizard_level_is=0;}
}
}
}
petitchiffre.Print(ol::ToString(wizard_level_is),xb+213,yb+199);






////////////////SWAP BOX///////////////////////////////////////////////////////////
Rect swap(Vec2D((xb+170),(yb+240)), Vec2D( 50,20));
swap.SetRoundness(7.5);
swap.Draw(CouleurFond.WithAlpha(0.5));
if(wizard_action==4){swap.Draw(CouleurFader); }
petitchiffre.Print("Swap",xb+230,yb+255);

if(window_focus_id==W_WIZARD && mouse_x>xb+170 && mouse_x<xb+220 && mouse_y>yb+240 && mouse_y<yb+260)
{
if(mouse_button==1 && mouse_released==0)
{
wizard_action=4;
mouse_released=1;
}
}

////////////ATTRIBUT (devices) : Set/Add/Reduce sur un attribut des fixtures//////////////
// Zone du bas (celle de "To Channels", inutilisee hors Replace/Swap). "" = Intensity (circuits).
{
static int wiz_last_z = 0;
if(wizard_action<=2)
{
 std::string wkeys[64];
 int nk=fxc_attr_keys_for_circuits(wizard_buffer_in, wkeys, 64);
 int cur=-1; // -1 = Intensity
 for(int i=0;i<nk;i++){ if(wkeys[i]==wizard_attr_key){cur=i;break;} }
 if(cur==-1){ wizard_attr_key[0]=0; }
 int step=0;

 petitchiffre.Print("Attribute:",xb+20,yb+300);
 // clic sur la case = attribut suivant (boucle), molette = dans les deux sens (comme Type/Action des bangers)
 Rect aName(Vec2D(xb+105,yb+283), Vec2D(160,24));
 aName.SetRoundness(7.5);
 aName.Draw(CouleurFond.WithAlpha(0.5));
 if(wizard_attr_key[0]){ aName.SetLineWidth(2); aName.DrawOutline(CouleurFader); }   // attribut d'appareil : contour orange (repere discret)
 else { aName.DrawOutline(CouleurLigne); }
 if(window_focus_id==W_WIZARD && mouse_x>xb+105 && mouse_x<xb+265 && mouse_y>yb+283 && mouse_y<yb+307
    && mouse_button==1 && mouse_released==0)
 { step=1; mouse_released=1; }
 // molette sur la zone : fait defiler les attributs (et ne pilote pas les circuits selectionnes)
 if(window_focus_id==W_WIZARD && mouse_x>xb+10 && mouse_x<xb+430 && mouse_y>yb+270 && mouse_y<yb+370)
 {
  wheel_used_by_window=1;
  int wd=mouse_z-wiz_last_z;
  if(wd>0){step=-1;} else if(wd<0){step=1;}
 }
 wiz_last_z=mouse_z;
 if(step!=0)
 {
  cur+=step;
  if(cur<-1){cur=nk-1;} else if(cur>=nk){cur=-1;}
  if(cur<0){ wizard_attr_key[0]=0; }
  else { snprintf(wizard_attr_key,sizeof(wizard_attr_key),"%s",wkeys[cur].c_str()); }
  wc_request_refresh();
 }
 petitchiffre.Print(wizard_attr_key[0] ? wizard_attr_key : "Intensity",xb+115,yb+300);

 char ainfo[72];
 if(wizard_attr_key[0]==0)
 {
  if(nk>0){ snprintf(ainfo,sizeof(ainfo),"Intensity of the selected channels (%d attributes available)",nk); }
  else    { snprintf(ainfo,sizeof(ainfo),"Intensity of the selected channels"); }
 }
 else
 {
  int nhave=0;
  for(int co=1;co<513;co++){ if(wizard_buffer_in[co]==1 && fxc_attr_output_for_circuit(co,wizard_attr_key)>0){nhave++;} }
  snprintf(ainfo,sizeof(ainfo),"%d / %d selected channels have this attribute",nhave,number_inchannels);
 }
 petitpetitchiffre.Print(ainfo,xb+20,yb+335);
}
else
{
 wizard_attr_key[0]=0; // Replace / Swap : intensite seulement
 wiz_last_z=mouse_z;
}
}

}


////////////////////recharger les memoires depuis la derniere sauvegarde////////////////////
// (recharge TOUTES les memoires : toute modif de memoire depuis la sauvegarde est perdue)
Rect cancelit(Vec2D((xb+20),(yb+380)), Vec2D( 110,30));
cancelit.SetRoundness(15);
cancelit.SetLineWidth(epaisseur_ligne_fader);

if(window_focus_id==W_WIZARD && mouse_x>xb+20 && mouse_x<xb+130 && mouse_y>yb+380 && mouse_y<yb+410 )
{
cancelit.Draw(CouleurFond.WithAlpha(0.5));
if(mouse_button==1 && mouse_released==0)
{
reset_indexs_confirmation();
index_wizard_do_reload_from_disk=1;
index_ask_confirm=1;
mouse_released=1;
}
}

cancelit.DrawOutline(CouleurLigne);

petitchiffre.Print("Reload mems",xb+38,yb+400);
////////////////////UNDO : annule la derniere action du Wizard////////////////////////////
Rect undoit(Vec2D((xb+175),(yb+380)), Vec2D( 80,30));
undoit.SetRoundness(15);
undoit.SetLineWidth(epaisseur_ligne_fader);
if(wizard_undo_available)
{
if(window_focus_id==W_WIZARD && mouse_x>xb+175 && mouse_x<xb+255 && mouse_y>yb+380 && mouse_y<yb+410 )
{
undoit.Draw(CouleurFond.WithAlpha(0.5));
if(mouse_button==1 && mouse_released==0)
{
reset_indexs_confirmation();
index_wizard_do_undo=1;
index_ask_confirm=1;
mouse_released=1;
}
}
undoit.DrawOutline(CouleurLigne);
petitchiffre.Print("Undo",xb+200,yb+400);
}
else
{
undoit.DrawOutline(CouleurLigne.WithAlpha(0.3));
petitchiffre.Print("Undo",xb+200,yb+400);
undoit.Draw(CouleurFond.WithAlpha(0.5));   // grise : rien a annuler
}
////////////////////FAIRE L ACTION DEMANDEE////////////////////////////////////
Rect doit(Vec2D((xb+285),(yb+380)), Vec2D( 110,30));
doit.SetRoundness(15);
doit.SetLineWidth(epaisseur_ligne_fader);

if(window_focus_id==W_WIZARD && mouse_x>xb+285 && mouse_x<xb+395 && mouse_y>yb+380 && mouse_y<yb+410 )
{
doit.Draw(CouleurFond.WithAlpha(0.5));
if(mouse_button==1 && mouse_released==0)
{
reset_indexs_confirmation();
if (!index_wizard_ch_mode)
{
index_do_wizard_mem=1;
}
else
{
index_do_wizard_ch=1;
}
index_ask_confirm=1;

}
}
doit.DrawOutline(CouleurLigne);

petitchiffre.Print("DO IT !",xb+320,yb+400);



return(0);
}
