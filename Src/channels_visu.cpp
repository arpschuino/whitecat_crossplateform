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

* \file channels_10_visu.cpp
* \brief {GUI file for the dmx channels}
* \author Christoph Guillermet
* \version {0.8.6.3}
* \date {12/02/2015}

 White Cat {- categorie} {- sous categorie {- sous categorie}}

*   G�re les fonction GUI de l'affichage des channels dmx
*
*   GUI fonctions for the dmx channels
*
 **/

#include "wc_tus.h"
#include "gui_boutons_rebuild1.h"
static void wc_draw_device_mark(int x0, int y0, int circ);   // [devices] repere device (defini plus bas)

int ChannelScroller( int ScrollX, int ScrollY)
{
    Line( Vec2D( ScrollX, ScrollY ), Vec2D( ScrollX,ScrollY+250)).Draw( CouleurLigne );



//sab 02/03/2014 unused var float yvy=0;
    float positiony=0;
//sab 02/03/2014 unused var int nbre_preset=0;


    if (!ClassicalChannelView)
    {
        // YChannels+pos_y_vision-(int)(scroll_channelspace* facteur_scroll_channel_space),i);


        for(int i=0; i<nbre_de_vues_circuits; i++)
        {
            if(Channel_View_MODE[i]==1)
            {
                Line( Vec2D(ScrollX,ScrollY+positiony), Vec2D( ScrollX+5,ScrollY+positiony)).Draw( CouleurLigne );
                minichiffre.Print( channel_view_Name[i],ScrollX+7,(int)(ScrollY+positiony+3));
                positiony=(ratioview*scroll_pos_preset[i]);

            }

        }

    }
    else
    {
        // marques alignées sur les vraies valeurs de scroll_channelspace (set_channel_scroll)
        Line( Vec2D(ScrollX,ScrollY+0),   Vec2D( ScrollX+10,ScrollY+0  )).Draw( CouleurLigne );
        petitpetitchiffre.Print( "  1" ,ScrollX+25,ScrollY+3   );
        Line( Vec2D(ScrollX,ScrollY+20),  Vec2D( ScrollX+10,ScrollY+20 )).Draw( CouleurLigne );
        petitpetitchiffre.Print( " 49" ,ScrollX+25,ScrollY+23  );
        Line( Vec2D(ScrollX,ScrollY+44),  Vec2D( ScrollX+10,ScrollY+44 )).Draw( CouleurLigne );
        petitpetitchiffre.Print( " 97" ,ScrollX+25,ScrollY+47  );
        Line( Vec2D(ScrollX,ScrollY+67),  Vec2D( ScrollX+10,ScrollY+67 )).Draw( CouleurLigne );
        petitpetitchiffre.Print( "145" ,ScrollX+25,ScrollY+70  );
        Line( Vec2D(ScrollX,ScrollY+92),  Vec2D( ScrollX+10,ScrollY+92 )).Draw( CouleurLigne );
        petitpetitchiffre.Print( "193" ,ScrollX+25,ScrollY+95  );
        Line( Vec2D(ScrollX,ScrollY+114), Vec2D( ScrollX+10,ScrollY+114)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "241" ,ScrollX+25,ScrollY+117 );
        Line( Vec2D(ScrollX,ScrollY+138), Vec2D( ScrollX+10,ScrollY+138)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "289" ,ScrollX+25,ScrollY+141 );
        Line( Vec2D(ScrollX,ScrollY+160), Vec2D( ScrollX+10,ScrollY+160)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "337" ,ScrollX+25,ScrollY+163 );
        Line( Vec2D(ScrollX,ScrollY+184), Vec2D( ScrollX+10,ScrollY+184)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "385" ,ScrollX+25,ScrollY+187 );
        Line( Vec2D(ScrollX,ScrollY+207), Vec2D( ScrollX+10,ScrollY+207)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "433" ,ScrollX+25,ScrollY+210 );
        Line( Vec2D(ScrollX,ScrollY+233), Vec2D( ScrollX+10,ScrollY+233)).Draw( CouleurLigne );
        petitpetitchiffre.Print( "481" ,ScrollX+25,ScrollY+236 );
    }

    Rect Curseur_ScrollChannel(Vec2D(ScrollX-10,ScrollY+scroll_channelspace-10),Vec2D(100,20));
    Curseur_ScrollChannel.SetRoundness(10);
    Curseur_ScrollChannel.SetLineWidth(epaisseur_ligne_fader);
    Curseur_ScrollChannel.DrawOutline(CouleurFader);

    if(Midi_Faders_Affectation_Type!=0  && mouse_x>ScrollX-10 && mouse_x<ScrollX+90 && mouse_y>ScrollY+scroll_channelspace && mouse_y<ScrollY+scroll_channelspace+20)
    {
        Curseur_ScrollChannel.DrawOutline(CouleurBlind);
        show_type_midi(1624,"Channels Handle" );
    }


    refresh_positions_preset_view_poignee();
    return(0);
}

int ClassicalChannelSpace( int xchan, int ychan,  int scroll)//les 512 circuits
{
    int num_circ=0;
    char chan_is[6];
    int xposch=0;
    int ypos_ch=0;
    int ypos_l=0;
//sab 02/03/2014 unused var bool showfrompreset=0;
    int showisup=0;//0 = equal 1= is up 2=is down

    float myalpha_channel=0.0;
    int maxchan_per_ligne=13;


    Rect ChannelRect(Vec2D(xchan,ypos_l),Vec2D(44,65));   // [devices] 40->44 : ecart entre cases 5px -> 1px (place pour le nom court)
    ChannelRect.SetRoundness(10);
    ChannelRect.SetLineWidth(epaisseur_ligne_fader);
    Rect LevelOverdock(Vec2D(xchan,ypos_l),Vec2D(20,13));
    Rect LevelOverTrack(Vec2D(xchan,ypos_l),Vec2D(35,13));
    Rect LevelModified(Vec2D(xchan,ypos_l),Vec2D(20,13));


    for (int l=0; l<43; l++)
    {
        if (l==42)
        {
            maxchan_per_ligne=9;   //derniere ligne � 512
        }

//on affiche et actionne que si les donn�es
//sont dans la fenetre de l espace circuit cad si la ligne et son incr�ments sont inferieurs au y de l espace fader // AFFICHAGE ONLY SELECTION PLUS BAS
        if
        (
            (index_show_faders==0 && ((((ychan*l)+ 40 - (int)((float)(scroll)* Ch_Scroll_Factor))>0)&&(((ychan*l) + 60 - (int)((float)(scroll)* Ch_Scroll_Factor))<hauteur_ecran)))
            ||
            (index_show_faders==1 && ((((ychan*l)+ 40 - (int)((float)(scroll)* Ch_Scroll_Factor))>0)&&(((ychan*l) + 60 - (int)((float)(scroll)* Ch_Scroll_Factor))<YFader)))
        )
        {
            for (int c=1; c<maxchan_per_ligne; c++)
            {
                num_circ=c+(l*12);
                xposch=45*c;
                ypos_ch= (int)((float)(scroll)* Ch_Scroll_Factor);
                ypos_l=ychan*l;

                if((ypos_l -ypos_ch)>-140 && ypos_l+ 40 -ypos_ch<hauteur_ecran)//condition d'affichage
                {

                    ChannelRect.MoveTo(Vec2D(((xchan-5) + (xposch)),((ypos_l)+ 36 -ypos_ch)));

                    unsigned char circuittoshow=wc::lvl_to_dmx8(bufferSequenciel[num_circ]) ;   // [2c-2B] 16 bit -> 8 bit pour affichage
                    showisup=0;

                    if  (bufferSequenciel[num_circ] < bufferBlind[num_circ])
                    {
                        showisup=1;
                    }
                    else if  (bufferSequenciel[num_circ] > bufferBlind[num_circ])
                    {
                        showisup=2;
                    }

//affichage valeur % ou dmx + BUFFER SAISIE
                    if(circuittoshow>0) // FORMULE MAGIQUE
                    {
                        myalpha_channel=((float)circuittoshow/255);
                        ChannelRect.Draw(CouleurNiveau.WithAlpha(myalpha_channel/2));
                    }

//NIVEAUX MIS PAR LES  FADERS Buffer general
                    if(bufferFaders[num_circ]>0) // FORMULE MAGIQUE
                    {
                        myalpha_channel=((float)bufferFaders[num_circ]/wc::LVL_MAX);   // [2c-2B] alpha 16 bit
                        ChannelRect.Draw(CouleurFader.WithAlpha(myalpha_channel/2));
                    }

//BLIND
                    if(index_blind==0)//differencec avec mem enregistrée
                    {

                        if(bufferSaisie[num_circ]!=Memoires[position_onstage][num_circ] && index_blink_change_memories==1 && !stage_is_crossfade_snapshot)
                        {
                            ChannelRect.Draw(CouleurNiveau.WithAlpha(alpha_blinker));
                        }
                    }
                    else{//difference avec mem enregistrée

                        if(bufferBlind[num_circ]!=Memoires[position_preset][num_circ]  && index_blink_change_memories==1)
                        {
                            ChannelRect.Draw(CouleurBlind.WithAlpha(alpha_blinker));
                        }
                    }



//Affichage circuits
                    if(c<100)
                    {
                        sprintf(chan_is," %d",num_circ);
                        petitchiffre.Print(chan_is ,(xchan + (xposch)),((ypos_l) + 50 -ypos_ch ),CENTER);
                    }
                    else if(c>=100)
                    {
                        sprintf(chan_is,"%d",num_circ);
                        petitchiffre.Print(chan_is ,((xchan + (xposch))-5),((ypos_l) + 50 - ypos_ch ),CENTER);
                    }


///////////////////////
                    switch(showisup)
                    {
                    case 1:
                        petitpetitchiffre.Print("+", (xchan + 15+(xposch)),((ypos_l) + 70 -ypos_ch),RIGHT );
                        break;
                    case 2:
                        petitpetitchiffre.Print("-", (xchan + 15+(xposch)),((ypos_l) + 70 -ypos_ch),RIGHT );
                        break;
                    }
///////////////////////

                    if(index_inspekt==1)
                    {
//Affiche du dernier dock survol�
                        if (show_who_is_in_FADER_DOCK[num_circ]==1 )
                        {
                            ChannelRect.DrawOutline(CouleurFader);
//affichage du niveau du dock survol�
                            LevelOverdock.MoveTo(Vec2D(((xchan-5) + (xposch))+20,((ypos_l)+ 90 - ypos_ch)));
                            LevelOverdock.Draw(CouleurFader);
                        }
//affichage du master  qui envoie le plus haut niveau au circuit
                        if(highest_level_comes_from_fader[num_circ]>0)//si le highest level exist : valeur faders de 1 � 48 quand attribu�
                        {
                            petitdoomInspekt.Print(ol::ToString(highest_level_comes_from_fader[num_circ]) ,((xchan + (xposch))+15),((ypos_l) + 62 - ypos_ch),CENTER);
                        }
                        if(i_m_over_a_track==1 && over_track_show_channel[num_circ]>0)
                        {
                            ChannelRect.DrawOutline(CouleurGreen);
                            LevelOverTrack.MoveTo(Vec2D(((xchan-5) + (xposch))-15,((ypos_l)+ 92 - ypos_ch)));
                            LevelOverTrack.Draw(CouleurGreen);
                        }
                    }


////////////////////////
                    if (!dmx_view)
                    {
                        if(circuittoshow>0)
                        {
                            circuitlevel.Print(ol::ToString((int)wc::lvl_to_pct(bufferSequenciel[num_circ])),(xchan + (xposch)),((ypos_l) + 74 - ypos_ch),CENTER );
                        }
//
                        if(bufferFaders[num_circ]>0)
                        {
                            circuitfaderlevel.Print(ol::ToString((int) (((float)(wc::lvl_to_dmx8(bufferFaders[num_circ])) /2.55))) ,(xchan + (xposch)),((ypos_l) + 84 - ypos_ch),CENTER );
                        }
//blind
                        if( index_blind==1 && bufferBlind[num_circ]>0)
                        {
                            circuitblindlevel.Print(ol::ToString((int) (((float)(wc::lvl_to_dmx8(bufferBlind[num_circ])) /2.55))) ,(xchan + (xposch)),((ypos_l) + 94 - ypos_ch),CENTER );
                        }
//affichage niveau inspekt fader
                        if(index_inspekt==1 && show_who_is_in_FADER_DOCK[num_circ]==1)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(((float)(FaderDockContains[over_fader][over_dock][num_circ]) /2.55))) ,(xchan + (xposch))+15,((ypos_l) + 100 -ypos_ch),CENTER );
                        }
//inspekt track
                        if(index_inspekt==1 && i_m_over_a_track==1 && over_track_show_channel[num_circ]>0)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(float(over_track_show_channel[num_circ]) /2.55)) ,(xchan + (xposch))-15,((ypos_l) + 100 -ypos_ch),CENTER );
                        }


//freeze
                        if(freeze_levels.count(num_circ))
                        {
                            ChannelRect.Draw(Rgba::BLACK.WithAlpha(0.55));   // gele : estompe numero + niveaux (le F et la valeur gelee restent nets)
                            petitchiffre.Print(ol::ToString((int) (((float)(freeze_levels.at(num_circ)) /2.55))) ,(xchan + (xposch))+10,((ypos_l) + 70 - ypos_ch),CENTER );
                            petitchiffre.SetColor(CouleurRougePur);
                            petitchiffre.Print("F" ,(xchan + (xposch))+15,((ypos_l) + 50 - ypos_ch),CENTER );
                            petitchiffre.SetColor(CouleurLigne);
                        }

//affichage 255
                    }
                    else
                    {
                        if(circuittoshow>0)
                        {
                            circuitlevel.Print(ol::ToString((int)circuittoshow) ,(xchan + (xposch)),((ypos_l) + 74 - ypos_ch),CENTER );
                        }
                        if(bufferFaders[num_circ]>0)
                        {
                            circuitfaderlevel.Print(ol::ToString((int)wc::lvl_to_dmx8(bufferFaders[num_circ])),(xchan + (xposch)),((ypos_l) + 84 - ypos_ch),CENTER );
                        }
//blind
                        if(index_blind==1 && bufferBlind[num_circ]>0 )
                        {
                            circuitblindlevel.Print(ol::ToString((int)wc::lvl_to_dmx8(bufferBlind[num_circ])),(xchan + (xposch)),((ypos_l) + 94 - ypos_ch),CENTER );
                        }
//affichage niveau inspekt fader
                        if(index_inspekt==1 && show_who_is_in_FADER_DOCK[num_circ]==1)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(FaderDockContains[over_fader][over_dock][num_circ])) ,(xchan + (xposch))+15,((ypos_l) + 100 -ypos_ch),CENTER );
                        }
//inspekt track
                        if(index_inspekt==1 && i_m_over_a_track==1)
                        {
                            petitpetitchiffre.Print(ol::ToString(over_track_show_channel[num_circ]) ,(xchan + (xposch))-15,((ypos_l) + 100 -ypos_ch),CENTER );
                        }


//freeze
                        if(freeze_levels.count(num_circ))
                        {
                            ChannelRect.Draw(Rgba::BLACK.WithAlpha(0.55));   // gele : estompe numero + niveaux (le F et la valeur gelee restent nets)
                            petitchiffre.Print(ol::ToString((int)(freeze_levels.at(num_circ))) ,(xchan + (xposch))+10,((ypos_l) + 70 - ypos_ch),CENTER );
                            petitchiffre.SetColor(CouleurRougePur);
                            petitchiffre.Print("F" ,(xchan + (xposch))+15,((ypos_l) + 50 - ypos_ch),CENTER );
                            petitchiffre.SetColor(CouleurLigne);
                        }
                    }

                    if(num_circ==go_channel_is && go_channel_is>0)
                    {
                        if(index_go==1 && index_pause==0)
                            ChannelRect.Draw(CouleurGreen.WithAlpha(alpha_blinker));
                        else
                            ChannelRect.DrawOutline(CouleurGreen);
                        minidoomblanc.Print("GO",(xchan + (xposch)),((ypos_l) + 80 - ypos_ch),CENTER );
                    }

                    if(num_circ==pause_channel_is && pause_channel_is>0)
                    {
                        if(index_go==1 && index_pause==1)
                            ChannelRect.Draw(CouleurYellow.WithAlpha(alpha_blinker));
                        else
                            ChannelRect.DrawOutline(CouleurYellow);
                        minidoomblanc.Print("PAUSE",(xchan + (xposch))-6,((ypos_l) + 80 - ypos_ch),CENTER );
                    }

//exclude from GM action
                    if(Channels_excluded_from_grand_master[num_circ]==1)
                    {
                        Circle CircleExcluded(xchan + xposch+26,ypos_l + 52 - ypos_ch, 3);
                        CircleExcluded.DrawOutline(CouleurBlind);
                    }

                    if(channel_is_touched_by_fader_fx[num_circ]==1)
                    {
                        Circle CircleTouchedbyFx(xchan + xposch+26,ypos_l + 61 - ypos_ch , 3);
                        switch(channel_is_touched_by_fader_type_fx[num_circ])
                        {
                        case 0://normal HTP
                            CircleTouchedbyFx.Draw(CouleurFader);
                            break;
                        case 1://off
                            CircleTouchedbyFx.Draw(CouleurFond);
                            break;
                        case 2://minus
                            CircleTouchedbyFx.Draw(CouleurRougePur);
                            break;
                        case 3://add
                            CircleTouchedbyFx.Draw(CouleurLigne);
                            break;
                        case 4://screen
                            CircleTouchedbyFx.Draw(CouleurLevel);
                            break;
                        case 5://exclusion
                            CircleTouchedbyFx.Draw(CouleurBleuProcedure);
                            break;
                        default:
                            break;
                        }
                        minichiffre.Print(ol::ToString(channel_is_touched_by_fader_number[num_circ]+1),xchan + xposch+30,ypos_l + 60 - ypos_ch );
                        CircleTouchedbyFx.DrawOutline(CouleurLigne);
                    }

wc_draw_device_mark((xchan-5)+(xposch), (ypos_l)+36-ypos_ch, num_circ);   // [devices]
//Affiche Selected
                    if (Selected_Channel[num_circ]==1)
                    {
                        ChannelRect.DrawOutline(CouleurLigne);
                    }

//etiquette niveau correction
                    if(channel_level_mofification_while_crossfade[num_circ]!=0)
                    {
                        LevelModified.MoveTo(Vec2D(xchan+xposch+20,((ypos_l)+ 70 - ypos_ch)));
                        LevelModified.Draw(CouleurBlind);
                        if (!dmx_view)
                        {
                            petitpetitchiffre.Print(ol::ToString((int) (((float)(channel_level_mofification_while_crossfade[num_circ]) /2.55))),(xchan + xposch+25),((ypos_l) + 80 - ypos_ch),RIGHT );
                        }
                        else
                        {
                            petitpetitchiffre.Print(ol::ToString(channel_level_mofification_while_crossfade[num_circ]),(xchan + xposch+25),((ypos_l) + 80 - ypos_ch),RIGHT );
                        }
                    }


//premier dimmer patch�
                    if(index_show_first_dim==1)
                    {
                        for(int llo=0; llo<4; llo++)
                        {
                            if(show_first_dim_array[num_circ][llo]!=0)
                            {
                                petitdoomrouge.Print(ol::ToString(show_first_dim_array[num_circ][llo]),(xchan + xposch -3),((ypos_l) + 62 - ypos_ch+(llo*10)));
                            }
                        }
                        if(show_more_than_one_dim[num_circ]==1)
                        {
                            petitdoomrouge.Print("+",(xchan + xposch +20),((ypos_l) + 60 - ypos_ch+2));
                        }
                    }

                }//fin condition d'affichage

            }
        }
    }
    return(0);
}



// [devices] Repere "device" : nom court (ShortName GDTF) en bas de la case du circuit, et au survol
// l'info "Ch N : appareil - mode" (affichee par RetourInfos a la place du retour secondaire).
static void wc_draw_device_mark(int x0, int y0, int circ)
{
    if(circ<1 || circ>512 || circuit_device_fx[circ]<0) return;
    int f=circuit_device_fx[circ];
    // contour gris discret : rattache visuellement le nom court a SA case (sinon il semble appartenir au circuit du dessous)
    { Rect o(Vec2D(x0,y0),Vec2D(44,65)); o.SetRoundness(10); o.SetLineWidth(1); o.DrawOutline(CouleurLigne.WithAlpha(0.25f)); }
    // ShortName GDTF en bas de la case (Prototype 9). Les valeurs techniques ont la priorite : nom grise sous un
    // niveau blind, masque en Inspekt dock/track.
    if(f<(int)wc_patch.size())
    {
        bool dim  = (index_blind==1 && bufferBlind[circ]>0);
        bool busy = (index_inspekt==1 && (show_who_is_in_FADER_DOCK[circ]==1 || (i_m_over_a_track==1 && over_track_show_channel[circ]>0)));
        // (Show 1st Output : un device n'affiche que son adresse de depart, en haut a gauche -> le bas reste libre)
        if(!busy)
        {
            TextRenderer& tr = petitpetitchiffregris;   // Prototype 9
            std::string nm=wc_patch[f].short_name.empty()?wc_patch[f].name:wc_patch[f].short_name;
            // Ecartement ADAPTATIF, lettre par lettre : ecart normal si le nom tient, sinon resserre de 0,5 px
            // puis 1 px entre deux lettres ; s'il ne tient toujours pas : resserre de 1 px et tronque.
            const float maxw=42.0f;
            std::vector<int> aw;
            for(size_t i=0;i<nm.size();i++){ char one[2]={nm[i],0}; aw.push_back(nm[i]==' ' ? 3 : tr.TextWidth(one)); }
            float sq=1.0f; size_t n=nm.size();
            const float levels[3]={0.0f,0.5f,1.0f};
            bool fits=false;
            for(int lv=0; lv<3 && !fits; lv++){
                float w=0; for(size_t i=0;i<nm.size();i++) w+=aw[i]-(i+1<nm.size()?levels[lv]:0.0f);
                if(w<=maxw){ sq=levels[lv]; fits=true; }
            }
            if(!fits){   // tronque au resserrement maximal
                float w=0; n=0;
                while(n<nm.size() && w+aw[n]<=maxw){ w+=aw[n]-sq; n++; }
            }
            while(n>0 && nm[n-1]==' ') n--;
            float w=0; for(size_t i=0;i<n;i++) w+=aw[i]-(i+1<n?sq:0.0f);
            float xf=(float)(x0+22)-w/2.0f;
            if(dim) tr.SetColor(CouleurLigne.WithAlpha(0.4f));
            for(size_t i=0;i<n;i++){
                if(nm[i]!=' '){ char one[2]={nm[i],0}; tr.Print(one, (int)(xf+0.5f), y0+62); }
                xf+=aw[i]-sq;
            }
            if(dim) tr.SetColor(CouleurLigne.WithAlpha(0.7f));
        }
    }
    if(window_focus_id==0 && index_over_channelspace==1 && mouse_x>=x0 && mouse_x<x0+45 && mouse_y>=y0 && mouse_y<y0+65)
    {
        if(f<(int)wc_patch.size())
        {
            // "Ch N : <ShortName> - <mode>", raccourci a la largeur de la zone d'info (sinon deborde)
            const wc::Fixture& fx=wc_patch[f];
            std::string mode, nm=fx.short_name;
            size_t p=fx.name.rfind(" (");
            if(p!=std::string::npos && fx.name.size()>p+3) mode=fx.name.substr(p+2, fx.name.size()-p-3);
            if(nm.empty()) nm=(p!=std::string::npos)?fx.name.substr(0,p):fx.name;
            char ln[160];
            if(mode.empty()) snprintf(ln,sizeof(ln),"Ch %d : %s",circ,nm.c_str());
            else snprintf(ln,sizeof(ln),"Ch %d : %s - %s",circ,nm.c_str(),mode.c_str());
            std::string t(ln);
            const int maxw=340;
            if(petitchiffre.TextWidth(t.c_str())>maxw){
                while(!t.empty() && petitchiffre.TextWidth((t+"...").c_str())>maxw) t.resize(t.size()-1);
                t+="...";
            }
            snprintf(channel_hover_info,sizeof(channel_hover_info),"%s",t.c_str());
        }
    }
}

int Draw_Channel_Preset_Title(int xchan, int ychan, int prst_v)
{

    Rect Background_title(Vec2D(xchan+40,ychan),Vec2D(210,20));
    Background_title.SetRoundness(5);
    Background_title.Draw(CouleurLigne.WithAlpha(0.05));

    neuromoyen.Print( ol::ToString(prst_v), xchan+25,ychan+15);

    if(wc_inline_editing(channel_view_Name[prst_v])) wc_inline_render(xchan+45, ychan+15, ychan+3, ychan+18);// [inline edit]
    else neuromoyen.Print( channel_view_Name[prst_v], xchan+45,ychan+15);
    Line(Vec2D(xchan,ychan+25),Vec2D(xchan+600,ychan+25)).Draw(CouleurLigne);


    Rect Build(Vec2D(xchan+520,ychan),Vec2D(55,20));
    Build.SetRoundness(3);

    if(prst_v!=0)//pas la vue patch�e
    {
        Rect M(Vec2D(xchan+435,ychan),Vec2D(20,20));
        M.SetRoundness(3);
        Rect F(Vec2D(xchan+460,ychan),Vec2D(20,20));
        F.SetRoundness(3);

        if(channel_view_mode_builder[prst_v]==1 && channel_view_type_of_behaviour[prst_v]==0)
        {
            M.Draw(CouleurBlind);
            F.Draw(CouleurFader);
        }

        switch(channel_view_type_of_behaviour[prst_v])
        {
        case 1:
            M.Draw(CouleurBlind);
            break;
        case 2:
            F.Draw(CouleurFader);
            break;
        default:
            break;
        }

        M.DrawOutline(CouleurLigne.WithAlpha(0.5));
        petitpetitchiffregris.Print("M",xchan+440,ychan+13);


        F.DrawOutline(CouleurLigne.WithAlpha(0.5));
        petitpetitchiffregris.Print("F",xchan+467,ychan+13);


        Rect All(Vec2D(xchan+485,ychan),Vec2D(30,20));
        All.SetRoundness(3);
        All.Draw(CouleurBlind.WithAlpha( channel_view_mode_builder[prst_v]));
        All.DrawOutline(CouleurLigne.WithAlpha(0.5));
        petitpetitchiffregris.Print("ALL",xchan+490,ychan+13);



        Build.DrawOutline(CouleurLigne.WithAlpha(0.5));
        petitpetitchiffregris.Print("Build View",xchan+524,ychan+13);

    }


    if(window_focus_id==0 )
    {
        if(mouse_y>ychan && mouse_y<ychan+20  )
        {
//TITRE VIEW
            if(mouse_x> xchan+40 && mouse_x<xchan+250)
            {
                Background_title.DrawOutline(CouleurLigne);
            }

//do build
            else if(mouse_x>  xchan+520 && mouse_x<xchan+575 && prst_v!=0 )
            {
                Build.DrawOutline(CouleurFader.WithAlpha(0.5));
                //logique a garder inside sinon ca plante grave !
                if(mouse_button==1 && mouse_released==0)
                {
                    channel_view_is=prst_v;
                    if(index_do_dock==1)
                    {
                        if(channel_view_type_of_behaviour[channel_view_is]==0 &&  channel_view_mode_builder[channel_view_is]==0)
                        {
                            index_ask_record_selection_of_view=1 ;
                            index_ask_confirm=1;
                            mouse_released=1;
                        }
                        else
                        {
                            index_ask_build_view=1;
                            index_ask_confirm=1;
                            mouse_released=1;
                        }
                    }

                    else if(index_do_modify==1)
                    {
                        index_ask_modify_selection_of_view=1 ;
                        index_ask_confirm=1;
                        mouse_released=1;
                    }
                    else if(index_do_report==1)
                    {
                        index_ask_report_selection_of_view=1;
                        index_ask_confirm=1;
                        mouse_released=1;
                    }
                    else if(index_main_clear==1)
                    {
                        index_ask_clear_selection_of_view=1;
                        index_ask_confirm=1;
                        mouse_released=1;
                    }
                }
            }

        }
    }

    return(0);
}


int Draw_Channel_Preset_View(int xchan, int ychan,  int prst_v)
{


    int num_circ=0;
    char chan_is[6];
    int xposch=0;
    int ypos_ch=0;
//sab 02/03/2014 unused var int ypos_l=0;
//sab 02/03/2014 unused var bool showfrompreset=0;
    int showisup=0;//0 = equal 1= is up 2=is down

    float myalpha_channel=0.0;
    int maxchan_per_ligne=12;
    int nbre_lignes=channel_number_of_lines[prst_v];



    Rect ChannelRect(Vec2D(xchan, ypos_ch),Vec2D(44,65));   // [devices] 40->44 : ecart entre cases 5px -> 1px
    ChannelRect.SetRoundness(10);
    ChannelRect.SetLineWidth(epaisseur_ligne_fader);
    Rect LevelOverdock(Vec2D(xchan, ypos_ch),Vec2D(35,13));
    Rect LevelOverTrack(Vec2D(xchan,ypos_ch),Vec2D(35,13));
    Rect LevelModified(Vec2D(xchan,ypos_ch),Vec2D(20,13));


//neuromoyen.Print(ol::ToString( nbre_lignes) ,xchan+400,ychan-40);
    for (int l=0; l<=nbre_lignes; l++)
    {
        if (l==nbre_lignes)
        {
            maxchan_per_ligne=channel_number_in_View[prst_v]%12;
        }

        for (int c=1; c<=maxchan_per_ligne; c++)
        {

            num_circ=Channel_View_ROUTING[prst_v][c+(l*12)-1];

            if(num_circ!=0 && num_circ<513)
            {

                xposch=45*c;
                ypos_ch=ychan+(l*(70));

                if(ypos_ch>-30 && ypos_ch<hauteur_ecran)//condition affichage
                {
                    int y0 = ypos_ch + 2;

                    ChannelRect.MoveTo(Vec2D(((xchan-5) + (xposch)), y0));

                    unsigned char circuittoshow=wc::lvl_to_dmx8(bufferSequenciel[num_circ]) ;   // [2c-2B] 16 bit -> 8 bit pour affichage
                    showisup=0;

                    if  (bufferSequenciel[num_circ] < bufferBlind[num_circ])
                    {
                        showisup=1;
                    }
                    else if  (bufferSequenciel[num_circ] > bufferBlind[num_circ])
                    {
                        showisup=2;
                    }

//affichage valeur % ou dmx + BUFFER SAISIE
                    if(circuittoshow>0) // FORMULE MAGIQUE
                    {
                        myalpha_channel=((float)circuittoshow/255);
                        ChannelRect.Draw(CouleurNiveau.WithAlpha(myalpha_channel/2));
                    }

//NIVEAUX MIS PAR LES  FADERS Buffer general
                    if(bufferFaders[num_circ]>0) // FORMULE MAGIQUE
                    {
                        myalpha_channel=((float)bufferFaders[num_circ]/wc::LVL_MAX);   // [2c-2B] alpha 16 bit
                        ChannelRect.Draw(CouleurFader.WithAlpha(myalpha_channel/2));
                    }

//BLIND
                    if(index_blind==0){//differencec avec mem enregistrée                    
                        if(bufferSaisie[num_circ]!=Memoires[position_onstage][num_circ] && index_blink_change_memories==1 && !stage_is_crossfade_snapshot)
                        {
                            ChannelRect.Draw(CouleurNiveau.WithAlpha(alpha_blinker));
                        }
                    }
                    else{//difference avec mem enregistrée

                        if(bufferBlind[num_circ]!=Memoires[position_preset][num_circ]  && index_blink_change_memories==1)
                        {
                            ChannelRect.Draw(CouleurBlind.WithAlpha(alpha_blinker));
                        }
                    }



//Affichage circuits
                    if(c<100)
                    {
                        sprintf(chan_is," %d",num_circ);
                        petitchiffre.Print(chan_is ,(xchan + (xposch)),ypos_ch +16,CENTER);
                    }
                    else if(c>=100)
                    {
                        sprintf(chan_is,"%d",num_circ);
                        petitchiffre.Print(chan_is ,((xchan + (xposch))-5),ypos_ch +16,CENTER);
                    }


///////////////////////
                    switch(showisup)
                    {
                    case 1:
                        petitpetitchiffre.Print("+", (xchan + 15+(xposch)),ypos_ch+30,RIGHT );
                        break;
                    case 2:
                        petitpetitchiffre.Print("-", (xchan + 15+(xposch)),ypos_ch+30,RIGHT );
                        break;
                    }
///////////////////////

                    if(index_inspekt==1)
                    {
//Affiche du dernier dock survol�
                        if (show_who_is_in_FADER_DOCK[num_circ]==1 )
                        {
                            ChannelRect.DrawOutline(CouleurFader);
//affichage du niveau du dock survol�
                            LevelOverdock.MoveTo(Vec2D(((xchan-5) + (xposch))+15, y0+52));
                            LevelOverdock.Draw(CouleurFader);
                        }
//affichage du master  qui envoie le plus haut niveau au circuit
                        if(highest_level_comes_from_fader[num_circ]>0)//si le highest level exist : valeur faders de 1 � 48 quand attribu�
                        {
                            petitdoomInspekt.Print(ol::ToString(highest_level_comes_from_fader[num_circ]) ,((xchan + (xposch))+15),ypos_ch+28,CENTER);
                        }
                        if(i_m_over_a_track==1 && over_track_show_channel[num_circ]>0)
                        {
                            ChannelRect.DrawOutline(CouleurGreen);
                            LevelOverTrack.MoveTo(Vec2D(((xchan-5) + (xposch))-15,y0+52));
                            LevelOverTrack.Draw(CouleurGreen);
                        }
                    }


////////////////////////
                    if (!dmx_view)
                    {
                        if(circuittoshow>0)
                        {
                            circuitlevel.Print(ol::ToString((int)wc::lvl_to_pct(bufferSequenciel[num_circ])),(xchan + (xposch)), ypos_ch+40,CENTER );
                        }
//
                        if(bufferFaders[num_circ]>0)
                        {
                            circuitfaderlevel.Print(ol::ToString((int) (((float)(wc::lvl_to_dmx8(bufferFaders[num_circ])) /2.55))) ,(xchan + (xposch)),ypos_ch+50,CENTER );
                        }
//blind
                        if( index_blind==1 && bufferBlind[num_circ]>0)
                        {
                            circuitblindlevel.Print(ol::ToString((int) (((float)(wc::lvl_to_dmx8(bufferBlind[num_circ])) /2.55))) ,(xchan + (xposch)),ypos_ch+60,CENTER );
                        }
//affichage niveau inspekt fader
                        if(index_inspekt==1 && show_who_is_in_FADER_DOCK[num_circ]==1)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(((float)(FaderDockContains[over_fader][over_dock][num_circ]) /2.55))) ,(xchan + (xposch))+15,ypos_ch+60,CENTER );
                        }
//inspekt track
                        if(index_inspekt==1 && i_m_over_a_track==1 && over_track_show_channel[num_circ]>0)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(float(over_track_show_channel[num_circ]) /2.55)) ,(xchan + (xposch))-15,ypos_ch+60,CENTER );
                        }


//freeze
                        if(freeze_levels.count(num_circ))
                        {
                            ChannelRect.Draw(Rgba::BLACK.WithAlpha(0.55));   // gele : estompe numero + niveaux (le F et la valeur gelee restent nets)
                            petitchiffre.Print(ol::ToString((int) (((float)(freeze_levels.at(num_circ)) /2.55))) ,(xchan + (xposch))+10, ypos_ch+30,CENTER );
                            petitchiffre.SetColor(CouleurRougePur);
                            petitchiffre.Print("F" ,(xchan + (xposch))+15, ypos_ch+16,CENTER );
                            petitchiffre.SetColor(CouleurLigne);
                        }

//affichage 255
                    }
                    else
                    {
                        if(circuittoshow>0)
                        {
                            circuitlevel.Print(ol::ToString((int)circuittoshow) ,(xchan + (xposch)),ypos_ch+40,CENTER );
                        }
                        if(bufferFaders[num_circ]>0)
                        {
                            circuitfaderlevel.Print(ol::ToString((int)wc::lvl_to_dmx8(bufferFaders[num_circ])),(xchan + (xposch)),ypos_ch+50,CENTER );
                        }
//blind
                        if(index_blind==1 && bufferBlind[num_circ]>0 )
                        {
                            circuitblindlevel.Print(ol::ToString((int)wc::lvl_to_dmx8(bufferBlind[num_circ])),(xchan + (xposch)), ypos_ch+60,CENTER );
                        }
//affichage niveau inspekt fader
                        if(index_inspekt==1 && show_who_is_in_FADER_DOCK[num_circ]==1)
                        {
                            petitpetitchiffre.Print(ol::ToString((int)(FaderDockContains[over_fader][over_dock][num_circ])) ,(xchan + (xposch))+15,ypos_ch+60,CENTER );
                        }
//inspekt track
                        if(index_inspekt==1 && i_m_over_a_track==1)
                        {
                            petitpetitchiffre.Print(ol::ToString(over_track_show_channel[num_circ]) ,(xchan + (xposch))-15,ypos_ch+60,CENTER );
                        }


//freeze
                        if(freeze_levels.count(num_circ))
                        {
                            ChannelRect.Draw(Rgba::BLACK.WithAlpha(0.55));   // gele : estompe numero + niveaux (le F et la valeur gelee restent nets)
                            petitchiffre.Print(ol::ToString((int)(freeze_levels.at(num_circ))) ,(xchan + (xposch))+10,ypos_ch+30,CENTER );
                            petitchiffre.SetColor(CouleurRougePur);
                            petitchiffre.Print("F" ,(xchan + (xposch))+15,ypos_ch+16,CENTER );
                            petitchiffre.SetColor(CouleurLigne);
                        }
                    }

                    if(num_circ==go_channel_is && go_channel_is>0)
                    {
                        if(index_go==1 && index_pause==0)
                            ChannelRect.Draw(CouleurGreen.WithAlpha(alpha_blinker));
                        else
                            ChannelRect.DrawOutline(CouleurGreen);
                        minidoomblanc.Print("GO",(xchan + (xposch)),ypos_ch+40,CENTER );
                    }

                    if(num_circ==pause_channel_is && pause_channel_is>0)
                    {
                        if(index_go==1 && index_pause==1)
                            ChannelRect.Draw(CouleurYellow.WithAlpha(alpha_blinker));
                        else
                            ChannelRect.DrawOutline(CouleurYellow);
                        minidoomblanc.Print("PAUSE",(xchan + (xposch))-6,ypos_ch+40,CENTER );
                    }

//exclude from GM action
                    if(Channels_excluded_from_grand_master[num_circ]==1)
                    {
                        Circle CircleExcluded(xchan + xposch+26, y0+11, 3);
                        CircleExcluded.DrawOutline(CouleurBlind);
                    }

                    if(channel_is_touched_by_fader_fx[num_circ]==1)
                    {
                        Circle CircleTouchedbyFx(xchan + xposch+26, y0+20, 3);
                        switch(channel_is_touched_by_fader_type_fx[num_circ])
                        {
                        case 0://normal HTP
                            CircleTouchedbyFx.Draw(CouleurFader);
                            break;
                        case 1://off
                            CircleTouchedbyFx.Draw(CouleurFond);
                            break;
                        case 2://minus
                            CircleTouchedbyFx.Draw(CouleurRougePur);
                            break;
                        case 3://add
                            CircleTouchedbyFx.Draw(CouleurLigne);
                            break;
                        case 4://screen
                            CircleTouchedbyFx.Draw(CouleurLevel);
                            break;
                        case 5://exclusion
                            CircleTouchedbyFx.Draw(CouleurBleuProcedure);
                            break;
                        default:
                            break;
                        }
                        minichiffre.Print(ol::ToString(channel_is_touched_by_fader_number[num_circ]+1),xchan + xposch+30,ypos_ch+20 );
                        CircleTouchedbyFx.DrawOutline(CouleurLigne);
                    }

wc_draw_device_mark((xchan-5)+(xposch), y0, num_circ);   // [devices]
//Affiche Selected
                    if (Selected_Channel[num_circ]==1)
                    {
                        ChannelRect.DrawOutline(CouleurLigne);
                    }


//etiquette niveau correction
                    if(channel_level_mofification_while_crossfade[num_circ]!=0)
                    {
                        LevelModified.MoveTo(Vec2D(xchan+xposch+20,y0+30));
                        LevelModified.Draw(CouleurBlind);
                        if (!dmx_view)
                        {
                            petitpetitchiffre.Print(ol::ToString((int) (((float)(channel_level_mofification_while_crossfade[num_circ]) /2.55))),(xchan + xposch+25),ypos_ch+40,RIGHT );
                        }
                        else
                        {
                            petitpetitchiffre.Print(ol::ToString(channel_level_mofification_while_crossfade[num_circ]),(xchan + xposch+25),ypos_ch+40,RIGHT );
                        }
                    }

//premier dimmer patch�
                    if(index_show_first_dim==1)
                    {
                        for(int llo=0; llo<4; llo++)
                        {
                            if(show_first_dim_array[num_circ][llo]!=0)
                            {
                                petitdoomrouge.Print(ol::ToString(show_first_dim_array[num_circ][llo]),(xchan + xposch -3), ypos_ch+28+(llo*10));
                            }
                        }
                        if(show_more_than_one_dim[num_circ]==1)
                        {
                            petitdoomrouge.Print("+",(xchan + xposch +15), ypos_ch+16);
                        }
                    }

                }//fin condition affichage

            }
        }
    }


    return(0);
}

int ChannelsMenuSelection(int chx, int chy)
{
    Rect Barre(Vec2D(chx,chy),Vec2D(largeur_ChannelMenu,30));
    Barre.Draw(CouleurFond);
    Rect BarreBas(Vec2D(chx,chy+25),Vec2D(555,28));
    BarreBas.Draw(CouleurFond);

    command_button_view(chx+0,chy+1,index_do_freeze,"Freeze","",1335);
    command_button_view(chx+70,chy+1,index_do_exclude,"Exclude","",1541);
    command_button_view(chx+140,chy+1,index_blind,"BLIND","Shift-F10",754);
    if (!multiple_direct_chan)
    {
        command_button_view(chx+210,chy+1,index_direct_chan,"Direct CH.","",1333);
    }
    else
    {
        command_button_view(chx+210,chy+1,index_direct_chan,"Direct x12","",1333);
    }

    command_button_view(chx+280,chy+1,index_inspekt,"View","",1334);
    command_button_view(chx+350,chy+1,index_do_hipass,"HiPass","",1542);
    command_button_view(chx+420,chy+1,index_do_fgroup,"FGroup","",1592);

    switch(Midi_Faders_Affectation_Type)
    {
    case 0:
        command_button_view(chx+490,chy+1,Midi_Faders_Affectation_Type,"MidiAffect","",1625);
        break;
    case 1:
        command_button_view(chx+490,chy+1,Midi_Faders_Affectation_Type,"MidiAff.X1","",1625);
        break;
    case 2:
        command_button_view(chx+490,chy+1,Midi_Faders_Affectation_Type,"MidiAff.X8","",1625);
        if(toggle_numerical_midi_way==0)
        {
        minidoomblanc.Print("P",chx+540,chy+25);
        }
        else
        {
        minidoomblanc.Print("CH",chx+540,chy+25);
        }
        break;
    default:
        break;
    }
    command_button_view(chx+560,chy+1,index_midi_mute,"MidiMute","",1277);
    command_button_view(chx+630,chy+1,index_global_midi_send_on_faders,"M.Out Fad.","",1593);
    command_button_view(chx+700,chy+1,index_do_dock,"STORE","F1",743);
    command_button_view(chx+770,chy+1,index_do_modify,"MODIFY","F2",744);
    command_button_view(chx+840,chy+1,index_do_report,"REPORT","F3",745);
    command_button_view(chx+910,chy+1,index_main_clear,"CLEAR","F4",746);
    command_button_view(chx+980,chy+1,index_show_main_menu,"MENUS","RIGHT CLICK",1634);
    command_button_view(chx+1050,chy+1,index_call_help,"Help","",1342);

//ligne séparatrice
    Line(Vec2D(chx,chy+26),Vec2D(chx+largeur_ChannelMenu-53,chy+26)).Draw(CouleurLigne);

//bloc Ch.View sous la ligne
    neuromoyen.Print("Ch.View:",chx,chy+44);

    Rect Classical(Vec2D(chx+70,chy+31),Vec2D(60,18));
    Classical.SetRoundness(5.0);
    Classical.Draw(CouleurFader.WithAlpha(ClassicalChannelView));
    Classical.DrawOutline(CouleurLigne.WithAlpha(0.4));
    petitchiffre.Print("Classical", chx+75,chy+45);
    if(window_focus_id==0 && Midi_Faders_Affectation_Type!=0 && mouse_x>chx+70 && mouse_x<chx+130 && mouse_y>chy+31 && mouse_y<chy+49)
    {
        Classical.DrawOutline(CouleurBlind);
        show_type_midi(1644,"Classical Channel View");
    }

    Rect Patched(Vec2D(chx+140,chy+31),Vec2D(60,18));
    Patched.SetRoundness(5.0);
    Patched.Draw(CouleurNiveau.WithAlpha(Channel_View_MODE[0]));
    Patched.DrawOutline(CouleurLigne.WithAlpha(0.4));
    petitchiffre.Print("Patched", chx+145,chy+45);
    if(window_focus_id==0 && Midi_Faders_Affectation_Type!=0 && mouse_x>chx+140 && mouse_x<chx+200 && mouse_y>chy+31 && mouse_y<chy+49)
    {
        Patched.DrawOutline(CouleurBlind);
        show_type_midi(1628,"Patched Channel View");
    }

    Rect ChooseChannelView(Vec2D(chx+210,chy+31),Vec2D(18,18));
    char tmp_hain[24];
    for(int i=1; i<16; i++)
    {
        ChooseChannelView.MoveTo(Vec2D(chx+210+((i-1)*23),chy+31));
        ChooseChannelView.Draw(CouleurNiveau.WithAlpha(Channel_View_MODE[i]));
        ChooseChannelView.DrawOutline(CouleurLigne.WithAlpha(0.4));
        petitchiffre.Print(ol::ToString(i),chx+215+((i-1)*23),chy+43,CENTER);
        if(window_focus_id==0 && Midi_Faders_Affectation_Type!=0 && mouse_x>chx+210+((i-1)*23) && mouse_x<chx+228+((i-1)*23) && mouse_y>chy+31 && mouse_y<chy+49)
        {
            ChooseChannelView.DrawOutline(CouleurBlind);
            sprintf(tmp_hain,"Channel View %d",i);
            show_type_midi(1628+i,tmp_hain);
        }
    }

    return(0);
}
