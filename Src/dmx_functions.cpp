/*-------------------------------------------------------------------------------------------------------------
                                 |
          CWWWWWWWW              | Copyright (C) 2009-2013  Christoph Guillermet
       WWWWWWWWWWWWWWW           |
       WWWWWWWWWWWWWWW           |               2026       Jacques Bouault - arpschuino.fr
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

* \file dmx_functions_13.cpp
* \brief {global fonctions for all interfaces and artnet}
* \author Christoph Guillermet
* \modified Jacques Bouault - arpschuino.fr - 2026
* \version {0.9.0}
* \date {2026}

 White Cat {- categorie} {- sous categorie {- sous categorie}}

*   Fonction global d'écriture du dmx vers toutes les interfaces et l'arnet, gère aussi l'écriture direct du signal dmx
par le processeur du pc, envoyer vers l'enttec open via les drivers D2XX
*
*   Global fonctions to write the dmx to the diferente interface and artnet, write too directly the dmx signal from the
PC CPU to be send to the enttec open dmx via the D2XX drivers
*
 **/

#include "wc_tus.h"
#include "network_artnet_3.h"
#include "audio_core.h"
#include "grider_calcul.h"
#include "sequentiel_core.h"
#include "channel.h"   // [Phase 1] moteur multi-paramètres (fixtures) — wc::Channel
#include "wc_levels.h"  // [Phase 2c] echelle des niveaux (dmx8 <-> lvl 16 bit)
int DoLock(int masterfader, int locklevel);
int do_send_bang();

#ifdef _WIN32
// --- Interfaces USB/FTDI/série — Windows (FTD2XX + Win32 serial) ---
#include <odmxusb.cpp>
#include <odmxusb.h>
Open_USB_DMX *pUsbDmx = NULL;
unsigned char DmxBlockEnttecOpen[513];
unsigned char dmxIN[513];  // utilisé par dmx_enttec_pro.cpp et dmx_sunlite.cpp ci-dessous
#include <dmx_enttec_pro.cpp>
#include <dmx_sunlite.cpp>
#else
// --- Backend DMX POSIX (Linux/macOS) ---
// Enttec Open DMX : POSIX serial 250000 baud + break via ioctl + pthread
// Enttec Pro      : POSIX serial 57600 baud, protocole Enttec identique Win32
// Sunlite         : non disponible (DLL Windows)
#include "dmx_backend_linux.h"
Open_USB_DMX *pUsbDmx = NULL;
unsigned char DmxBlockEnttecOpen[513];
unsigned char dmxIN[513];
#endif

// [Phase 1 — fixtures] Un wc::Channel par OUTPUT (sortie DMX physique, 1..512).
// Terminologie : 'circuit' = canal de contrôle logique ; 'output' = sortie DMX
// physique (ex-'dimmer'). Le patch relie un circuit à un ou plusieurs outputs.
// Cohabitation : re-synchronisé chaque frame depuis MergerArray/Patch/curves,
// puis render() écrit DmxBlock. Reproduit le rendu historique (étape 1b/1c).
static wc::Channel wc_outputs[513];

int Init_single_dmx_interface(int which) {
    switch (which) {
    case 1:
        initialisation_client_artnet();
        ConstructArtPoll();
        ConstructArtPollReply();
        nbrbytessended = sendto(sockartnet, ArtPollBuffer, sizeof(ArtPollBuffer), 0, (SOCKADDR *)&sinS, sinsize);
        ArtDmx();
        nbrbytessended = sendto(sockartnet, ArtDmxBuffer, sizeof(ArtDmxBuffer), 0, (SOCKADDR *)&sinS, sinsize);
        index_init_dmx_ok = 1;
        break;

    case 2:
        pUsbDmx = new Open_USB_DMX();
        if (pUsbDmx == NULL) {
            sprintf(string_display_dmx_params, "Impossible to load DLL");
            return (0);
        }
        sprintf(string_display_dmx_params, "Pointer Created");
        rest(100);
        if (pUsbDmx != NULL) {
            int iRet;
            iRet = pUsbDmx->open_dmx_devices();
            sprintf(string_display_dmx_params, "Enttec Open Dmx return :%d", iRet);
            if (iRet == 0) {
                sprintf(string_display_dmx_params, "Impossible to open interface, is it PLUGGED ?");
                return (0);
            }
            index_init_dmx_ok = 1;
            for (int ko = 0; ko < 513; ko++) {
                DmxBlockEnttecOpen[ko] = DmxBlock[ko + 1];
            }
            pUsbDmx->send_dmx_packet(DmxBlockEnttecOpen);
        } else {
            sprintf(string_display_dmx_params, "Interface Opened !");
            index_init_dmx_ok = 1;
        }
        break;

    case 3:
        Detect_EnttecProOut();
        Open_EnttecProOut();
        break;

    case 4:
        open_sunlite();
        index_init_dmx_ok = 1;
        break;

    default:
        break;
    }
    return (0);
}

int Init_dmx_interface() {
    for (int i = 1; i <= 4; i++) {
        if (dmx_interface_active[i]) {
            Init_single_dmx_interface(i);
        }
    }
    // Une interface dont l'init échoue (ex. Enttec Pro activé dans la config mais non
    // branché) remet index_init_dmx_ok=0 et coupe TOUTES les sorties, Art-Net compris.
    // On recalcule : la sortie DMX est "prête" dès qu'au moins une interface est active
    // (un sendto/write vers une interface absente échoue silencieusement, sans gêner les
    // autres). Même logique que SelectDmxDevice().
    index_init_dmx_ok = 0;
    for (int i = 1; i <= 4; i++) {
        if (dmx_interface_active[i]) { index_init_dmx_ok = 1; break; }
    }
    return (0);
}

////////////////////////////////////////////////////////////////////////////////
int Close_single_dmx_interface(int which) {
    switch (which) {
    case 1:
        fermeture_client_artnet();
        break;
    case 2:
        if (pUsbDmx != NULL) {
            pUsbDmx->close_dmx_devices();
        }
        sprintf(string_display_dmx_params, "Interface Closed");
        rest(100);
        if (pUsbDmx != NULL) {
            delete pUsbDmx;
            pUsbDmx = NULL;
            sprintf(string_display_dmx_params, "Pointer Deleted");
        }
        break;
    case 3:
        Close_EnttecProOut();
        break;
    case 4:
        close_sunlite();
        break;
    default:
        break;
    }
    return (0);
}

int Close_dmx_interface() {
    for (int i = 1; i <= 4; i++) {
        if (dmx_interface_active[i]) {
            Close_single_dmx_interface(i);
        }
    }
    index_init_dmx_ok = 0;
    if (index_init_EnttecPROIN_ok == 1) {
        Close_ProIn();
    }
    return (0);
}
////////////////////////////////////////////////////////////////////////////////
int check_if_dmx_change() {
    for (int iop = 0; iop < 512; iop++) {
        if (artnet_backup[iop] != DmxBlock[iop]) {
            do_send_on_change = 1;
            break;
        }
    }
    return (0);
}

int SendData_to_interface() {
    if (index_init_dmx_ok == 1) {
        if (dmx_interface_active[1]) {
            ArtDmx();
            check_if_dmx_change();
            if (do_send_on_change == 1) {
                nbrbytessended = sendto(sockartnet, ArtDmxBuffer, sizeof(ArtDmxBuffer), 0, (SOCKADDR *)&sinS, sinsize);
                do_send_on_change = 0;
                for (int bup = 0; bup < 512; bup++) {
                    artnet_backup[bup] = DmxBlock[bup];
                }
            }
        }
        if (dmx_interface_active[2]) {
            for (int ko = 0; ko < 513; ko++) {
                DmxBlockEnttecOpen[ko] = DmxBlock[ko + 1];
            }
            if (pUsbDmx != NULL) {
                pUsbDmx->send_dmx_packet(DmxBlockEnttecOpen);
            }
        }
        if (dmx_interface_active[3]) {
            int res3 = Enttec_Pro_SendData(6, DmxBlock, 513, NULL); // 1 start code + 512 canaux, max spec Enttec Pro
            if (res3 < 0)
#ifdef _WIN32
                sprintf(string_display_dmx_params, "EnttecPro: WriteFile FAILED (handle=%p)", com_handle_);
#else
                sprintf(string_display_dmx_params, "EnttecPro: SendData FAILED (fd=%d)", com_handle_);
#endif
        }
        if (dmx_interface_active[4]) {
            sunlite_send_data();
        }
    }
    return (0);
}

////////////////////////////////////////////////////////////////////////////////
int Attribute_ArtNet(int aff, int ddok) {
    if (DockIsSelected[aff][ddok] == 1 && DockTypeIs[aff][ddok] == 2) {
        for (int pp = 0; pp < 512; pp++) {
            FaderDockContains[aff][ddok][pp] = ArtNet_16xUniverse_Receiving[pp][DockNetIs[aff][ddok]];
        }
    }
    return (0);
}

///////////////////////////////////////////////////////////////////////////////////

int refresh_modified_levels_in_crossfade() {
    for (int i = 0; i < 513; i++) {
        // [2c-2B] 1 pas de modif crossfade = 1 unite DMX -> x257 en 16 bit ; clamp 0..65535
        int v = (int)bufferSaisie[i] + channel_level_mofification_while_crossfade[i] * 257;
        if (v > wc::LVL_MAX) { v = wc::LVL_MAX; }
        if (v < 0) { v = 0; }
        bufferSaisie[i] = (unsigned short)v;
    }
    reset_modified_levels_in_crossfade();
    return (0);
}

int do_crossfade() {

    if (index_go == 0 && index_pause == 0 && index_go_back == 0) {
        prepare_crossfade();
        floatX1 = niveauX1;
        floatX2 = niveauX2;
        crossfade_done_time = 0;
    }

    if (index_go == 1 && index_pause == 0) {
        crossfade_done_time++;
        if (actual_time > (crossfade_start_time + crossfade_time_delay_out)) {
            floatX1 -= fraction_X1_out;
            if (floatX1 < 0) {
                floatX1 = 0.0;
            }
            niveauX1 = (int)floatX1;
            crossfade_time_delay_out = 0;
        }
        if (actual_time > (crossfade_start_time + crossfade_time_delay_in)) {
            floatX2 += fraction_X2_in;
            if (floatX2 > wc::LVL_MAX) {
                floatX2 = wc::LVL_MAX;
            }
            niveauX2 = (int)floatX2;
            crossfade_time_delay_in = 0;
        }
        if (niveauX1 == 0 && niveauX2 == wc::LVL_MAX) {

            next_mem_crossfade_finished(position_preset);
            refresh_modified_levels_in_crossfade(); // modification fleches pdt crossfade
            index_go = 0;
            if (index_auto_mute_cuelist_speed == 1 && crossfade_speed != 64) {
                is_raccrochage_midi_remote[493] = 1;
            }
            if (auto_reset_crossfade_speed_on_link == 1 &&
                (Links_Memoires[position_onstage] == 0 || index_link_is_on == 0)) {
                crossfade_speed = 64;
            }

            crossfade_done_time = 0;
            // sab 02/03/2014 sprintf(string_time_left_is,"");
            strcpy(string_time_left_is, "");

            if (index_link_speed_crossfade_to_gpl1 == 1) {
                grid_crossfade_speed[0] = crossfade_speed;
                midi_levels[1508] = crossfade_speed;
            }
            if (midi_send_out[491] == 1) {
                index_send_midi_out[491] = 1;
            } // x1
            if (midi_send_out[492] == 1) {
                index_send_midi_out[492] = 1;
            } // x2
            // auto go
            if (Links_Memoires[position_onstage] == 1 && index_link_is_on == 1) {
                crossfade_start_time = actual_time;
                prepare_crossfade();
                floatX1 = niveauX1;
                floatX2 = niveauX2;
                index_go = 1;
                do_send_bang();
                // integration du gridplayer 1
                if (show_gridplayer_in_seq == 1) {
                    // [fix grid -1] memoire sans pas (-1) : ne pas ecrire -1-1 = -2 comme destination
                    // (le grid player y atterrissait a la fin d'un fondu en cours -> case pas "-1")
                    if (set_from_seq_gridplayer1_next_step[position_preset] != -1) {
                        grid_in_preset[0][0] = index_grider_selected[0];
                        grid_in_preset[0][1] = set_from_seq_gridplayer1_next_step[position_preset] - 1;
                    }
                    if (set_from_seq_gridplayer1_next_step[position_preset] != -1 &&
                        set_from_seq_gridplayer1_next_step[position_preset] != index_grider_step_is[0]) {
                        gridder_prepare_cross(0, index_grider_selected[0],
                                              set_from_seq_gridplayer1_next_step[position_preset] - 1);
                        grider_is_playing[0] = 1;
                        grid_crossfade_start_time[0] = actual_time;
                    }
                }
            }
        }
    }
    if (index_go == 1 || index_go_back == 1) {
        if (midi_send_out[491] == 1) {
            index_send_midi_out[491] = 1;
        } // x1
        if (midi_send_out[492] == 1) {
            index_send_midi_out[492] = 1;
        } // x2
    }

    return (0);
}

int do_goback() {

    if (index_go_back == 1 && index_pause == 0) {
        crossfade_done_time = 0;
        crossfade_time_delay_in = 0;
        crossfade_time_delay_out = 0;

        floatX1 += fraction_X1_out;
        if (floatX1 > wc::LVL_MAX) {
            floatX1 = wc::LVL_MAX;
        }
        niveauX1 = (int)floatX1;

        floatX2 -= fraction_X2_in;
        if (floatX2 < 0) {
            floatX2 = 0.0;
        }
        niveauX2 = (int)floatX2;

        // integration du gridplayer 1
        if (show_gridplayer_in_seq == 1 && set_from_seq_gridplayer1_next_step[position_onstage] != -1) {
            grider_is_playing[0] = 0;
            grid_floatX1[0] += grid_fraction_X1_out[0];
            if (grid_floatX1[0] > 255.0) {
                grid_floatX1[0] = 255.0;
            }
            grid_niveauX1[0] = (int)grid_floatX1[0];
            grid_floatX2[0] -= grid_fraction_X2_in[0];
            if (grid_floatX2[0] < 0.0) {
                grid_floatX2[0] = 0.0;
            }
            grid_niveauX2[0] = (int)grid_floatX2[0];
        }

        if (niveauX1 == wc::LVL_MAX && niveauX2 == 0) {
            // sab 02/03/2014 crossfade_done_time=0;sprintf(string_time_left_is,"");
            crossfade_done_time = 0;
            strcpy(string_time_left_is, "");

            index_go_back = 0;
            if (index_auto_mute_cuelist_speed == 1 && crossfade_speed != 64) {
                is_raccrochage_midi_remote[493] = 1;
            }
            crossfade_speed = 64;
            refresh_integrated_gridplayer1();
            if (index_link_speed_crossfade_to_gpl1 == 1) {
                grid_crossfade_speed[0] = crossfade_speed;
                midi_levels[1508] = crossfade_speed;
            }
        }
    }
    return (0);
}

/////////////////////////////////////////////////////////////////////////////////
int prepare_lfos(int cmptfader, int dksel) {
    if (lfo_speed[cmptfader] < 64) {
        fraction_lfo_in[cmptfader] =
            65535.0 / (time_per_dock[cmptfader][dksel][1] * (((float)BPS_RATE) * (64.0 / lfo_speed[cmptfader])));
        fraction_lfo_out[cmptfader] =
            65535.0 / (time_per_dock[cmptfader][dksel][3] * (((float)BPS_RATE) * (64.0 / lfo_speed[cmptfader])));
        time_delay_in[cmptfader] =
            (int)(time_per_dock[cmptfader][dksel][0] * (((float)BPS_RATE) * (64.0 / lfo_speed[cmptfader])));
        time_delay_out[cmptfader] =
            (int)(time_per_dock[cmptfader][dksel][0] * (((float)BPS_RATE) * (64.0 / lfo_speed[cmptfader])));
    } else if (lfo_speed[cmptfader] == 64) {
        fraction_lfo_in[cmptfader] = 65535.0 / (time_per_dock[cmptfader][dksel][1] * BPS_RATE);
        fraction_lfo_out[cmptfader] = 65535.0 / (time_per_dock[cmptfader][dksel][3] * BPS_RATE);
        time_delay_in[cmptfader] = (int)(time_per_dock[cmptfader][dksel][0] * BPS_RATE);
        time_delay_out[cmptfader] = (int)(time_per_dock[cmptfader][dksel][2] * BPS_RATE);
    } else if (lfo_speed[cmptfader] > 64) {
        fraction_lfo_in[cmptfader] =
            65535.0 /
            (time_per_dock[cmptfader][dksel][1] *
             (((float)BPS_RATE * 3) / (lfo_speed[cmptfader] - 62))); //-62 evite un passage de temps pas bon, cf curseur
        fraction_lfo_out[cmptfader] =
            65535.0 / (time_per_dock[cmptfader][dksel][3] * (((float)BPS_RATE * 3) / (lfo_speed[cmptfader] - 62)));
        time_delay_in[cmptfader] =
            (int)(time_per_dock[cmptfader][dksel][0] *
                  (((float)BPS_RATE * 3) /
                   (lfo_speed[cmptfader] - 62))); //-62 evite un passage de temps pas bon, cf curseur
        time_delay_out[cmptfader] =
            (int)(time_per_dock[cmptfader][dksel][2] * (((float)BPS_RATE * 3) / (lfo_speed[cmptfader] - 62)));
    }

    return (0);
}

int do_lfos() {
    for (int cmptfader = 0; cmptfader < core_user_define_nb_faders; cmptfader++) {

        int dockis = detect_dock_used(cmptfader);
        prepare_lfos(cmptfader, dockis);
        index_lfoing[cmptfader] = 0; // pour lock faisait bugguer le next step

        ////////////////////////////ONCE/////////////////////////////////////////////////////////////////
        if (is_dock_for_lfo_selected[cmptfader][dockis] == 0 && lfo_cycle_is_on[cmptfader] == 0) // ONCE CASE
        {
            // up only once
            if (lfo_mode_is[cmptfader] == 1 &&
                actual_time > (start_time_for_delays[cmptfader] + time_delay_in[cmptfader])) {
                index_lfoing[cmptfader] = 1;
                faders_in_float[cmptfader] += fraction_lfo_in[cmptfader];
                if (faders_in_float[cmptfader] > 65535) {
                    faders_in_float[cmptfader] = 65535;
                }
                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                lfo_running_is_upward[cmptfader] = 1;
                if (faders_in_float[cmptfader] >= 65535) {
                    lfo_mode_is[cmptfader] = 0;
                    faders_in_float[cmptfader] = 65535.0;
                }
                // ONSTOP UP LIMITE
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] > LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) {
                    // Fader[cmptfader]=LevelStopPos[cmptfader];
                    fader_set_level(cmptfader, LevelStopPos[cmptfader]);
                    lfo_mode_is[cmptfader] = 0;
                    ActionnateStopOn[cmptfader] = 0;
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }

            }

            // down only once
            else if (lfo_mode_is[cmptfader] == 2 &&
                     actual_time > (start_time_for_delays[cmptfader] + time_delay_out[cmptfader])) {
                index_lfoing[cmptfader] = 1;
                faders_in_float[cmptfader] -= fraction_lfo_out[cmptfader];
                if (faders_in_float[cmptfader] < 0) {
                    faders_in_float[cmptfader] = 0;
                }
                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                lfo_running_is_upward[cmptfader] = 0;
                if (faders_in_float[cmptfader] == 0.0) {
                    lfo_mode_is[cmptfader] = 0;
                    faders_in_float[cmptfader] = 0.0;
                }
                // ONSTOP DOWN LIMITE
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] < LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) {
                    // Fader[cmptfader]=LevelStopPos[cmptfader];
                    fader_set_level(cmptfader, LevelStopPos[cmptfader]);
                    lfo_mode_is[cmptfader] = 0;
                    ActionnateStopOn[cmptfader] = 0;
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }
            }
        }
        ////////////////////////////////LOOP ON ONCE//////////////////////////////////////////////////////////////////
        if (is_dock_for_lfo_selected[cmptfader][dockis] == 1 &&
            lfo_cycle_is_on[cmptfader] == 0) // LOOP LFO ON ONE DOCK ONLY ( NO DOCK CYCLING)
        {
            // up On Fade IN only
            if (lfo_mode_is[cmptfader] == 1 &&
                actual_time > (start_time_for_delays[cmptfader] + time_delay_in[cmptfader])) {
                index_lfoing[cmptfader] = 1;
                faders_in_float[cmptfader] += fraction_lfo_in[cmptfader];
                if (faders_in_float[cmptfader] > 65535) {
                    faders_in_float[cmptfader] = 65535;
                }
                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                // ONSTOP est butee haute de la boucle
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] > LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) { // Fader[cmptfader]=LevelStopPos[cmptfader];
                    fader_set_level(cmptfader, LevelStopPos[cmptfader]);
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }

                lfo_running_is_upward[cmptfader] = 1;
                if (faders_in_float[cmptfader] >= 65535) {
                    start_time_for_delays[cmptfader] = actual_time;
                    faders_in_float[cmptfader] = 0.0;
                    // Fader[cmptfader]=0;
                    fader_set_level(cmptfader, 0);
                }

                if (faders_in_float[cmptfader] == 0.0) // renvoi next dock quand à 0 pos
                {
                    if (lfo_do_next_step[cmptfader][1] == 1) // down dock
                    {
                        for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                            if (DockIsSelected[cmptfader][tt] == 1) {
                                DockIsSelected[cmptfader][tt] = 0;
                                if (tt < core_user_define_nb_docks - 1) {
                                    DockIsSelected[cmptfader][tt + 1] = 1;
                                    break;
                                } else if (tt == core_user_define_nb_docks - 1) {
                                    DockIsSelected[cmptfader][0] = 1;
                                    break;
                                }
                            }
                        }
                    } else if (lfo_do_next_step[cmptfader][0] == 1) // up dock
                    {
                        for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                            if (DockIsSelected[cmptfader][tt] == 1) {
                                DockIsSelected[cmptfader][tt] = 0;
                                if (tt > 0) {
                                    DockIsSelected[cmptfader][tt - 1] = 1;
                                    break;
                                } else if (tt == 0) {
                                    DockIsSelected[cmptfader][core_user_define_nb_docks - 1] = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            // down On Fade OUT only
            else if (lfo_mode_is[cmptfader] == 2 &&
                     actual_time > (start_time_for_delays[cmptfader] + time_delay_out[cmptfader])) {
                index_lfoing[cmptfader] = 1;
                faders_in_float[cmptfader] -= fraction_lfo_out[cmptfader];
                if (faders_in_float[cmptfader] < 0) {
                    faders_in_float[cmptfader] = 0;
                }
                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                // ONSTOP est plancher de la boucle
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] < LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) {
                    //    Fader[cmptfader]=255;
                    fader_set_level(cmptfader, 65535);// [fader 16 bit] full
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }

                lfo_running_is_upward[cmptfader] = 0;
                if (faders_in_float[cmptfader] == 0.0) {
                    // Fader[cmptfader]=255;
                    fader_set_level(cmptfader, 65535);// [fader 16 bit] full
                    faders_in_float[cmptfader] = 65535.0;
                    start_time_for_delays[cmptfader] = actual_time;
                    if (lfo_do_next_step[cmptfader][1] == 1) {
                        for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                            if (DockIsSelected[cmptfader][tt] == 1) {
                                DockIsSelected[cmptfader][tt] = 0;
                                if (tt < core_user_define_nb_docks - 1) {
                                    DockIsSelected[cmptfader][tt + 1] = 1;
                                    break;
                                } else if (tt == core_user_define_nb_docks - 1) {
                                    DockIsSelected[cmptfader][0] = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (lfo_do_next_step[cmptfader][0] == 1) {
                        for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                            if (DockIsSelected[cmptfader][tt] == 1) {
                                DockIsSelected[cmptfader][tt] = 0;
                                if (tt > 0) {
                                    DockIsSelected[cmptfader][tt - 1] = 1;
                                    break;
                                } else if (tt == 0) {
                                    DockIsSelected[cmptfader][core_user_define_nb_docks - 1] = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        /////////////////////CYCLING SMOOTH IN OUT/ SAW///////////////////////////
        if (lfo_cycle_is_on[cmptfader] == 1) // LOOP LFO ( CYCLING + TIMES)
        {

            index_lfoing[cmptfader] = 1;
            // up way
            if (lfo_running_is_upward[cmptfader] == 1 &&
                actual_time > (start_time_for_delays[cmptfader] + time_delay_in[cmptfader])) {
                faders_in_float[cmptfader] += fraction_lfo_in[cmptfader];
                if (faders_in_float[cmptfader] > 65535) {
                    faders_in_float[cmptfader] = 65535;
                }

                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                // ONSTOP est plancher de la boucle
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] < LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) { // Fader[cmptfader]=LevelStopPos[cmptfader];
                    fader_set_level(cmptfader, LevelStopPos[cmptfader]);
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }
                lfo_running_is_upward[cmptfader] = 1;
                if (faders_in_float[cmptfader] == 65535) {// [fader 16 bit]
                    faders_in_float[cmptfader] = 65535.0;
                    // Fader[cmptfader]=255;
                    fader_set_level(cmptfader, 65535);// [fader 16 bit] full
                    start_time_for_delays[cmptfader] = actual_time;
                    lfo_running_is_upward[cmptfader] = 0;
                }
            }
            // down
            else if (lfo_running_is_upward[cmptfader] == 0 &&
                     actual_time > (start_time_for_delays[cmptfader] + time_delay_out[cmptfader])) {
                faders_in_float[cmptfader] -= fraction_lfo_out[cmptfader];
                if (faders_in_float[cmptfader] < 0) {
                    faders_in_float[cmptfader] = 0;
                }
                if (FaderIsFlash[cmptfader] == 0) // tous calculs ok si pas de flash
                {
                    // Fader[cmptfader]=int(faders_in_float[cmptfader]);
                    fader_set_level(cmptfader, int(faders_in_float[cmptfader]));
                }

                // ONSTOP est plancher de la boucle
                if (ActionnateStopOn[cmptfader] == 1 && StopPosOn[cmptfader] == 1 &&
                    (Fader[cmptfader] == LevelStopPos[cmptfader] || Fader[cmptfader] < LevelStopPos[cmptfader]) &&
                    FaderIsFlash[cmptfader] == 0) {
                    // Fader[cmptfader]=LevelStopPos[cmptfader];
                    fader_set_level(cmptfader, LevelStopPos[cmptfader]);
                }
                // report midi
                midi_levels[cmptfader] = (wc::lvl_to_dmx8(Fader[cmptfader]) / 2);// [fader 16 bit]
                if (midi_send_out[cmptfader] == 1) {
                    index_send_midi_out[cmptfader] = 1;
                }

                if (faders_in_float[cmptfader] == 0.0) {
                    faders_in_float[cmptfader] = 0.0;
                    if (ActionnateStopOn[cmptfader] == 0 && FaderIsFlash[cmptfader] == 0) {
                        // Fader[cmptfader]=0;
                        fader_set_level(cmptfader, 0);
                    }

                    start_time_for_delays[cmptfader] = actual_time;
                    prepare_lfos(cmptfader, dockis);
                    lfo_running_is_upward[cmptfader] = 1;

                    if (is_dock_for_lfo_selected[cmptfader][dockis] == 1) {
                        if (lfo_do_next_step[cmptfader][1] == 1) {
                            start_time_for_delays[cmptfader] = actual_time;
                            for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                                if (DockIsSelected[cmptfader][tt] == 1) {
                                    DockIsSelected[cmptfader][tt] = 0;
                                    if (tt < core_user_define_nb_docks - 1) {
                                        DockIsSelected[cmptfader][tt + 1] = 1;
                                        break;
                                    } else if (tt == core_user_define_nb_docks - 1) {
                                        DockIsSelected[cmptfader][0] = 1;
                                        break;
                                    }
                                }
                            }
                        } else if (lfo_do_next_step[cmptfader][0] == 1) {
                            start_time_for_delays[cmptfader] = actual_time;
                            for (int tt = 0; tt < core_user_define_nb_docks; tt++) {
                                if (DockIsSelected[cmptfader][tt] == 1) {
                                    DockIsSelected[cmptfader][tt] = 0;
                                    if (tt > 0) {
                                        DockIsSelected[cmptfader][tt - 1] = 1;
                                        break;
                                    } else if (tt == 0) {
                                        DockIsSelected[cmptfader][core_user_define_nb_docks - 1] = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    // si pas bouclé, juste une sequence
                    else if (is_dock_for_lfo_selected[cmptfader][dockis] == 0) {
                        lfo_cycle_is_on[cmptfader] = 0;
                    }
                }
            }
        }
        if (index_lfoing[cmptfader] == 1) {
            index_fader_is_manipulated[cmptfader] = 1; // pour direct channel
            if (FaderLocked[cmptfader] == 1 &&
                LockFader_is_FullLevel[cmptfader] == 1) // masterisation au lock des autres faders
            {
                DoLock(cmptfader, Fader[cmptfader]); // remasterisation des niveaux
                // changement du niveau de lock, si on l augmente au dessus de son niveau de lock stocké
                if (Fader[cmptfader] > StateOfFaderBeforeLock[cmptfader] && FaderIsFlash[cmptfader] == 0) {
                    StateOfFaderBeforeLock[cmptfader] = Fader[cmptfader];
                }
            }
        }
        /////CYCLE NETX / PREVIOUS ///////////////
        if (lfo_cycle_steps[cmptfader] == 1 && lfo_do_next_step[cmptfader][0] == 1 && dockis == 0) {
            lfo_do_next_step[cmptfader][0] = 0;
            lfo_do_next_step[cmptfader][1] = 1;
        } else if (lfo_cycle_steps[cmptfader] == 1 && lfo_do_next_step[cmptfader][1] == 1 &&
                   dockis == core_user_define_nb_docks - 1) {
            lfo_do_next_step[cmptfader][1] = 0;
            lfo_do_next_step[cmptfader][0] = 1;
        }
        ////////////////////////////////
    }
    return (0);
}

//////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////

static int directch_written[48] = { -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
                                    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1 };   // [direct channel] derniere valeur ecrite par chaque fader

int Merger_Faders() {

    // merging des valeurs des faders en HTP
    // [2c-2B] faders 8 bit (FaderDoDmx 0-255) convertis en 16 bit (x257) pour merger
    // dans les buffers pipeline 16 bit. Clamps a wc::LVL_MAX (65535).
    int tmp_val = 0;
    for (int h = 0; h < 513; h++) {
        bufferFaders[h] = 0;
        channel_is_touched_by_fader_fx[h] = 0;
        for (int cif = 0; cif < core_user_define_nb_faders; cif++) {
            unsigned short fd = FaderDoDmx[cif][h];  // [fader 16 bit] FaderDoDmx deja 16 bit (0-65535)
            switch (fader_mode_with_buffers[cif]) {
            case 0: // HTP normal
                if (!fader_fx_route[cif])
                {
                    bufferFaders[h] = Tmax(bufferFaders[h], fd);
                }
                else
                {
                    if (fd > 0) {
                        bufferSequenciel[h] = Tmax(bufferSequenciel[h], fd);
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                break;
            case 1: // Exclude rendering
                // rien ne se passe, ne sont pas reportés dans le buffer fader
                break;
            case 2: // substract
                if (!fader_fx_route[cif])
                {
                    tmp_val = bufferFaders[h] - fd;
                    if (tmp_val < 0) {
                        tmp_val = 0;
                    }
                    bufferFaders[h] = tmp_val;
                }
                else
                {
                    if (fd > 0) {
                        tmp_val = bufferSequenciel[h] - fd;
                        if (tmp_val < 0) {
                            tmp_val = 0;
                        }
                        bufferSequenciel[h] = tmp_val;
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                break;
            case 3: // add
                if (!fader_fx_route[cif])
                {
                    if (fd > 0) {
                        tmp_val = bufferFaders[h] + fd;
                        if (tmp_val > wc::LVL_MAX) {
                            tmp_val = wc::LVL_MAX;
                        }
                        bufferFaders[h] = tmp_val;
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                else
                {
                    if (fd > 0) {
                        tmp_val = bufferSequenciel[h] + fd;
                        if (tmp_val > wc::LVL_MAX) {
                            tmp_val = wc::LVL_MAX;
                        }
                        bufferSequenciel[h] = tmp_val;
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                break;
            case 4: // screen
                if (!fader_fx_route[cif])
                {
                    tmp_val = (int)((fd + bufferFaders[h]) / 2);
                    if (tmp_val > wc::LVL_MAX) {
                        tmp_val = wc::LVL_MAX;
                    } else if (tmp_val < 0) {
                        tmp_val = 0;
                    }
                    if (fd > 0) {
                        bufferFaders[h] = tmp_val;
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                else
                {
                    tmp_val = (int)((fd + bufferSequenciel[h]) / 2);
                    if (tmp_val > wc::LVL_MAX) {
                        tmp_val = wc::LVL_MAX;
                    } else if (tmp_val < 0) {
                        tmp_val = 0;
                    }
                    if (fd > 0) {
                        bufferSequenciel[h] = tmp_val;
                        channel_is_touched_by_fader_fx[h] = 1;
                        channel_is_touched_by_fader_number[h] = cif;
                        channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                    }
                }
                break;
            case 5: // exclusion
                if (!fader_fx_route[cif])
                {
                    if (fd > 0) {
                        if (fd < bufferFaders[h]) {
                            tmp_val = bufferFaders[h] - fd;
                            if (tmp_val < 0) {
                                tmp_val = 0;
                            }
                            bufferFaders[h] = tmp_val;
                            channel_is_touched_by_fader_fx[h] = 1;
                            channel_is_touched_by_fader_number[h] = cif;
                            channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                        } else {
                            tmp_val = fd - bufferFaders[h];
                            if (tmp_val < 0) {
                                tmp_val = 0;
                            }
                            bufferFaders[h] = tmp_val;
                            channel_is_touched_by_fader_fx[h] = 1;
                            channel_is_touched_by_fader_number[h] = cif;
                            channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                        }
                    }
                }
                else
                {
                    if (fd > 0) {
                        if (fd < bufferSequenciel[h]) {
                            tmp_val = bufferSequenciel[h] - fd;
                            if (tmp_val < 0) {
                                tmp_val = 0;
                            }
                            bufferSequenciel[h] = tmp_val;
                            channel_is_touched_by_fader_fx[h] = 1;
                            channel_is_touched_by_fader_number[h] = cif;
                            channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                        } else {
                            tmp_val = fd - bufferSequenciel[h];
                            if (tmp_val < 0) {
                                tmp_val = 0;
                            }
                            bufferSequenciel[h] = tmp_val;
                            channel_is_touched_by_fader_fx[h] = 1;
                            channel_is_touched_by_fader_number[h] = cif;
                            channel_is_touched_by_fader_type_fx[h] = fader_mode_with_buffers[cif];
                        }
                    }
                }
                break;
            default:
                break;
            }
        }
    }

    return (0);
}

int calculs_etats_faders_et_contenus() {
    calculation_on_faders_done = 0;
    ////////////////////////LOCK
    for (int f = 0; f < core_user_define_nb_faders; f++) {
        if (FaderLocked[f] == 1 && LockFader_is_FullLevel[f] == 1) // masterisation au lock des autres faders
        {
            locklevel = Fader[f];
            DoLock(f, Fader[f]); // remasterisation des niveaux
        }
        /////////////////////////
        if (FaderIsFlash[f] == 1 && FaderIsFlashBefore[f] == 0) {
            LevelFaderBeforeFlash[f] = Fader[f];
            // [flash] montee instantanee, SANS damper : le flash est momentane, il ne doit pas
            // etre lisse. On ecrit Fader directement et on raccorde l'etat du damper a la meme
            // valeur (sinon la boucle damper du MAIN remonterait/redescendrait le fader en lisse).
            Fader[f] = 65535; // [fader 16 bit] full
            Fader_dampered[f].fix_all_damper_state_value(65535);
            Fader_dampered[f].set_target_val(65535);
            midi_levels[f] = (wc::lvl_to_dmx8(Fader[f]) / 2);
            index_fader_is_manipulated[f] = 1;
            FaderIsFlashBefore[f] = FaderIsFlash[f];
        } else if (FaderIsFlash[f] == 0 && FaderIsFlashBefore[f] == 1) {
            // [flash] retour instantane au niveau d'avant flash, SANS damper (idem ci-dessus).
            Fader[f] = LevelFaderBeforeFlash[f];
            Fader_dampered[f].fix_all_damper_state_value(LevelFaderBeforeFlash[f]);
            Fader_dampered[f].set_target_val(LevelFaderBeforeFlash[f]);
            midi_levels[f] = (wc::lvl_to_dmx8(Fader[f]) / 2);
            index_fader_is_manipulated[f] = 1;
            FaderIsFlashBefore[f] = FaderIsFlash[f];
        }

        ////////////////////////
        // report des valeurs des docks aux faders
        for (int d = 0; d < core_user_define_nb_docks; d++) {
            if (DockIsSelected[f][d] == 1) {
                bool _echo16 = false; // [echo 16 bit] dock echo -> sortie 16 bit directe (court-circuite le dock 8 bit)
                bool _grid16 = false; // [grid 16 bit] dock grid -> sortie 16 bit directe (crossfade fin, court-circuite le dock 8 bit)
                bool _mem16 = false;  // [mem16] dock memoire -> sortie 16 bit directe (positions tetes mobiles, court-circuite le dock 8 bit)
                bool _chaser16 = false;// [chaser16] dock chaser -> sortie 16 bit directe (court-circuite le dock 8 bit)
                switch (DockTypeIs[f][d]) {
                    // artnet
                case 2:
                    for (int pp = 0; pp < 513; pp++) {
                        FaderDockContains[f][d][pp] = (int)ArtNet_16xUniverse_Receiving[pp][(DockNetIs[f][d])];
                    }
                    break;
                    // DMX IN
                case 3:
                    for (int ppin = 0; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] = (int)dmxIN[ppin + 1];
                    }
                    break;
                    // VIDEO TRACKING
                case 4:
                    for (int ppin = 0; ppin < 514; ppin++) {
                        FaderDockContains[f][d][ppin] = (int)buffer_tracker[ppin];
                    }
                    break;
                    // MEMOIRES
                case 5:
                    for (int ppin = 0; ppin < 514; ppin++) {
                        FaderDockContains[f][d][ppin] = wc::lvl_to_dmx8(Memoires[(DockHasMem[f][d])][ppin]);// [mem16] dock 8 bit (compat/display) ; sortie 16 bit reelle ci-dessous
                    }
                    _mem16 = true; // [mem16] sortie directe 16 bit depuis Memoires
                    break;
                case 6: // report et controle des fadersAudio
                    Control_Audio_thruth_faders(f, d, 0);
                    break;
                case 7: // report et controle des fadersAudio
                    Control_Audio_thruth_faders(f, d, 1);
                    break;
                case 8: // report et controle des fadersAudio
                    Control_Audio_thruth_faders(f, d, 2);
                    break;

                case 10: // direct channeling remoting
                    if (!index_fader_is_manipulated[f])
                    {
                        // [fix] ne relire le circuit QUE s'il a ete change par autre chose que ce fader (GO, clavier...).
                        // Avant : relecture a chaque image de la valeur qu'on venait d'ecrire (apres courbe) -> boucle
                        // fader <-> circuit : le fader "resistait" ou ne descendait plus.
                        int _dcur = (int)bufferSequenciel[(FaderDirectChan[f][d])];
                        if (_dcur == directch_written[f]) break;
                        directch_written[f] = _dcur;
                        beforeloop_for_directch[f] = Fader[f];
                        Fader[f] = (unsigned short)_dcur;  // [fader 16 bit] direct 16 bit
                        if (Fader[f] == 65535) {
                            midi_levels[f] = 127;
                        } else {
                            midi_levels[f] = (int)wc::lvl_to_dmx8(Fader[f]) / 2;
                        }
                        if (beforeloop_for_directch[f] != Fader[f]) {
                            index_send_midi_out[f] = 1;
                        }
                    }
                    else
                    {
                        { // [fix] Fader[f] est en 16 bit (0-65535) : l'utiliser comme index de curve_report[16][256]
                          // lisait hors tableau (niveau aleatoire). Meme courbe interpolee que les autres docks.
                          int _dcv = FaderCurves[f]; if (_dcv < 0 || _dcv > 15) _dcv = 0;
                          int _dp  = (int)(((long long)Fader[f] * 255 * 256) / 65535);   // [fix] position sur l'echelle 0..255 (x256) : courbe lineaire = identite exacte
                          int _di  = _dp >> 8, _df = _dp & 0xFF;
                          int _d0  = 255 - curve_report[_dcv][_di];
                          int _d1  = 255 - curve_report[_dcv][_di < 255 ? _di + 1 : 255];
                          int _dv  = _d0 * 257 + ((_d1 - _d0) * 257 * _df) / 256;
                          if (_dv < 0) _dv = 0; if (_dv > 65535) _dv = 65535;
                          bufferSaisie[(FaderDirectChan[f][d])] = (unsigned short)_dv;   // buffer saisi, 16 bit
                          directch_written[f] = _dv;   // valeur ecrite par CE fader : ne pas la relire
                        }
                        index_fader_is_manipulated[f] = 0;
                    }
                    break;

                case 11: // chasers
                    for (int ppin = 1; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] = wc::lvl_to_dmx8((unsigned short)MergerBufferChasers[(ChaserAffectedToDck[f][d])][ppin]);// [chaser16] dock 8 bit (compat) ; sortie 16 bit ci-dessous
                    }
                    _chaser16 = true; // [chaser16] sortie directe 16 bit depuis MergerBufferChasers
                    break;
                case 12: // grid
                    for (int ppin = 1; ppin < 513; ppin++) {
                        if (ppin < grider_begin_channel_is - 1) {
                            FaderDockContains[f][d][ppin] =
                                0; // nettoyage à cause de l adressage   si chgt adresse faut nettoyer le buffer
                        }
                        if (ppin + grider_begin_channel_is - 1 < 513) // eviter débordement hors des 513 circuits
                        {
                            FaderDockContains[f][d][ppin + grider_begin_channel_is - 1] =
                                wc::lvl_to_dmx8(buffer_gridder[(faders_dock_grid_affectation[f][d])][ppin - 1]); // [grid 16 bit] dock 8 bit (compat) ; sortie 16 bit reelle ci-dessous
                        }
                    }
                    _grid16 = true; // [grid 16 bit] sortie directe 16 bit depuis buffer_gridder
                    break;
                case 13: // fgroup

                    for (int ppin = 1; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] = 0;
                    }

                    for (int fg = 0; fg < 48; fg++) {
                        if (fgroup[f][d][fg] == 1) {
                            for (int ppin = 1; ppin < 513; ppin++) {
                                FaderDockContains[f][d][ppin] =
                                    Tmax(FaderDockContains[f][d][ppin], (unsigned char)FaderDoDmx[fg][ppin]); // [fader 16 bit] etape1: contenu reste 8 bit
                            }
                        }
                    }
                    break;

                case 14: // mover
                    for (int ppin = 1; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] = buffer_moving_head[ppin];
                    }
                    break;
                case 15: // draw
                    //  if(drawing_bitmap==0)
                    //   {
                    // calcul normal
                    for (int ppin = 1; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] = 0;
                        for (int p = 0; p < 500; p++) {
                            if (draw_preset_channel_routing[(DrawAffectedToDck[f][d])][p] == ppin) {
                                FaderDockContains[f][d][ppin] =
                                    int(255 * draw_preset_levels[(DrawAffectedToDck[f][d])][p]);
                            }
                        }
                    }
                    //  }
                    break;
                case 16: // echo
                    for (int ppin = 1; ppin < 513; ppin++) {
                        FaderDockContains[f][d][ppin] =
                            int(255.0 * echo_levels[(echo_affected_to_dock[f][d])][0][ppin - 1]);
                    }
                    _echo16 = true; // [echo 16 bit] sortie directe depuis echo_levels (float) ci-dessous
                    break;
                default:
                    break;
                }

                // data normal

                // [fader 16 bit] courbe INTERPOLEE : Fader[f] 16 bit -> idx=octet fort, frac=octet faible.
                // niveau courbe (0-255) interpole entre curve[idx] et curve[idx+1], remis a l'echelle 16 bit (x257).
                int _cv  = FaderCurves[f];
                int _pos = (int)(((long long)Fader[f] * 255 * 256) / 65535);   // [fix] echelle 255 tranches de 257 (et non 256 de 256) :
                int _idx = _pos >> 8;                                      //       courbe lineaire = identite exacte (avant : jusqu'a +1 cran DMX)
                int _frc = _pos & 0xFF;
                int _c0  = 255 - curve_report[_cv][_idx];
                int _c1  = 255 - curve_report[_cv][_idx < 255 ? _idx + 1 : 255];
                int _curve16 = _c0 * 257 + ((_c1 - _c0) * 257 * _frc) / 256; // 0..65535
                if (_echo16) {
                    // [echo 16 bit] echo_levels (float 0-1) -> 16 bit directement, sans la
                    // quantification 256 paliers du dock 8 bit (animation echo fluide). Courbe
                    // appliquee comme pour les autres docks.
                    int _ech = echo_affected_to_dock[f][d];
                    for (int j = 1; j < 514; j++) {
                        float _el = echo_levels[_ech][0][j - 1];
                        if (_el < 0.0f) _el = 0.0f;
                        if (_el > 1.0f) _el = 1.0f;
                        int _e16 = (int)(65535.0f * _el);
                        FaderDoDmx[f][j] = (unsigned short)(((long long)_e16 * _curve16) / 65535);
                    }
                } else if (_grid16) {
                    // [grid 16 bit] buffer_gridder (16 bit) -> FaderDoDmx directement, avec l'adressage
                    // du dock grid (offset grider_begin_channel_is), sans quantification 8 bit -> crossfade fin.
                    int _gpl = faders_dock_grid_affectation[f][d];
                    for (int j = 1; j < 514; j++) FaderDoDmx[f][j] = 0;
                    for (int ppin = 1; ppin < 513; ppin++) {
                        int _k = ppin + grider_begin_channel_is - 1;
                        if (_k >= 1 && _k < 513) {
                            unsigned short _g = buffer_gridder[_gpl][ppin - 1];
                            FaderDoDmx[f][_k] = (unsigned short)(((long long)_g * _curve16) / 65535);
                        }
                    }
                } else if (_mem16) {
                    // [mem16] Memoires (16 bit) -> FaderDoDmx directement (1:1), sans quantification 8 bit
                    // -> positions tetes mobiles preservees quand une memoire est docke sur un fader.
                    int _mm = DockHasMem[f][d];
                    for (int j = 1; j < 514; j++) {
                        unsigned short _v = Memoires[_mm][j];
                        FaderDoDmx[f][j] = (unsigned short)(((long long)_v * _curve16) / 65535);
                    }
                } else if (_chaser16) {
                    // [chaser16] MergerBufferChasers (16 bit) -> FaderDoDmx directement (1:1), sans quantif 8 bit.
                    int _ch = ChaserAffectedToDck[f][d];
                    for (int j = 1; j < 514; j++) {
                        unsigned short _v = (unsigned short)MergerBufferChasers[_ch][j];
                        FaderDoDmx[f][j] = (unsigned short)(((long long)_v * _curve16) / 65535);
                    }
                } else {
                    for (int j = 1; j < 514; j++) {
                        // contenu du dock = ratio 8 bit (0-255) ; produit -> 16 bit
                        FaderDoDmx[f][j] = (unsigned short)(((long)FaderDockContains[f][d][j] * _curve16) / 255);
                    }
                }
            }
        }
    }
    calculation_on_faders_done = 1;
    return (0);
}
////////////////////////////////////////////////////////////////////////////////
int Merger_Sequenciel() {
    for (int p = 1; p < 514; p++) {
        // [crossfade 16 bit] niveauX1/X2 (0-65535) = position de crossfade -> le /LVL_MAX normalise
        // (ratio 0..1), il NE convertit PAS l'echelle (delta deja 16 bit). A niveauX1=65535 c'est l'identite.
        if (bufferSaisie[p] == bufferBlind[p]) {
            bufferSequenciel[p] = bufferBlind[p];
        } else if (bufferSaisie[p] > bufferBlind[p]) {
            // [2c-2B] arithmetique ENTIERE (x niveauX1 puis /255) : a niveauX1=255 c'est l'identite
            // exacte, les bits FINS (sous l'octet fort) sont preserves. Le float /255*255 les detruisait.
            bufferSequenciel[p] =
                bufferBlind[p] + (int)((long long)(bufferSaisie[p] - bufferBlind[p]) * niveauX1 / wc::LVL_MAX);// [16 bit] long long : evite overflow 32 bit (65535*65535)
        } else if (bufferSaisie[p] < bufferBlind[p]) {
            bufferSequenciel[p] =
                bufferSaisie[p] + (int)((long long)(bufferBlind[p] - bufferSaisie[p]) * niveauX2 / wc::LVL_MAX);// [16 bit] long long : evite overflow 32 bit
        }
        if (index_crossfading == 1 || index_pause == 1) {
            // [2c-2B] modif manuelle de crossfade : 1 pas = 1 unite DMX -> x257 en 16 bit
            int mod = channel_level_mofification_while_crossfade[p] * 257;
            int v = (int)bufferSequenciel[p] + mod;
            if (v < 0) { v = 0; }
            if (v > wc::LVL_MAX) { v = wc::LVL_MAX; }
            bufferSequenciel[p] = (unsigned short)v;
        }
    }
    return (0);
}
////////////////////////////////////////////////////////////////////////////////
// ============================================================================
// [LTP faders] Parametres des devices pris en main par les faders (le dernier monte gagne).
// Chaque fader actif (mode Normal, dock "circuits" qui memorise des devices, niveau > 0) tire les
// parametres qu'il possede vers sa valeur, en proportion de sa course, du plus ancien au plus
// recent (ordre de sortie de zero). Base = sortie du sequentiel (crossfade output_devval -> preset).
//  - GO (debut de fondu) : les valeurs affichees deviennent le depart du fondu, les faders montes
//    perdent la main (a reprendre en redescendant a zero puis en remontant).
//  - Reglage manuel (Control Fixtures...) d'un parametre : reprend la main sur ce parametre.
// Sequences : un compteur croissant date chaque evenement (montee de fader, GO, reglage manuel).
// ============================================================================
static unsigned int   ltp_seq = 0;
static unsigned int   ltp_fader_act[48];       // date de prise de main du fader (0 = inactif)
static unsigned short ltp_fader_prev_lvl[48];
static int            ltp_fader_prev_dock[48];
static unsigned int   ltp_go_seq = 0;          // date du dernier GO
static unsigned int   ltp_manual_seq[514];     // date du dernier reglage manuel de l'output
static unsigned short ltp_shadow[514];         // output_devval a l'image precedente (detection reglage manuel)
static int            ltp_prev_niveauX2 = 0;
static bool           ltp_init = false;
static int            ltp_list[48], ltp_list_n = 0;   // faders qui ont la main, du plus ancien au plus recent
static unsigned short ltp_list_lvl[48];

// [LTP faders] circuit du device auquel appartient chaque output de parametre (0 = aucun),
// recalcule a chaque image (ltp_faders_prepare) : sert aux docks "memoire".
static int ltp_out_circ[514];

// [LTP faders] Le dock actif du fader f porte-t-il un parametre pour l'output o ? -> sa valeur.
//  - dock "circuits" (type 0) : parametres memorises dans le dock (Store/Modify/Report/HiPass) ;
//  - dock "memoire" (type 5)  : parametres de la memoire, pour les devices ALLUMES dans la memoire
//    (sinon le fader prendrait la main sur tout le plateau) ; suit la memoire si on la re-enregistre.
static inline bool ltp_dock_param(int f, int o, int& val)
{
    int d = dock_used_by_fader_is[f];
    if (d < 0 || d > 5) return false;
    if (DockTypeIs[f][d] == 0) {
        if (!FaderDock_devmask[f][d][o]) return false;
        val = FaderDock_devval[f][d][o];
        return true;
    }
    if (DockTypeIs[f][d] == 5) {
        int m = DockHasMem[f][d];
        int c = ltp_out_circ[o];
        if (m < 0 || m > 9999 || c < 1 || c > 512 || Memoires[m][c] == 0) return false;
        val = Memoires_devval[m][o];
        return true;
    }
    return false;
}

static inline int ltp_apply(int o, int v)
{
    for (int k = 0; k < ltp_list_n; k++) {
        int f = ltp_list[k];
        if (ltp_fader_act[f] <= ltp_manual_seq[o]) continue;   // reglage manuel plus recent
        int fd;
        if (!ltp_dock_param(f, o, fd)) continue;
        v = v + (int)((long long)(fd - v) * ltp_list_lvl[k] / wc::LVL_MAX);
    }
    return v;
}

// [LTP faders] Valeur REELLEMENT envoyee pour l'output o (gel, fondu du sequentiel, faders qui ont
// la main) : ce que l'on voit. Sert a l'affichage de Control Fixtures, aux reglages (sans saut)
// et a l'enregistrement des docks.
unsigned short ltp_effective_devval(int o)
{
    if (o < 1 || o > 513) return 0;
    if (devval_frozen[o]) return devval_freeze_val[o];
    int from = output_devval[o], to = devval_preset[o];
    int v = from + (int)((long long)(to - from) * niveauX2 / wc::LVL_MAX);
    if (ltp_list_n > 0) v = ltp_apply(o, v);
    if (v < 0) v = 0;
    if (v > 65535) v = 65535;
    return (unsigned short)v;
}

// [LTP faders] fader qui a la main sur l'output o (le plus recent), -1 si aucun.
int ltp_owner_of(int o)
{
    if (o < 1 || o > 513) return -1;
    for (int k = ltp_list_n - 1; k >= 0; k--) {
        int f = ltp_list[k];
        if (ltp_fader_act[f] <= ltp_manual_seq[o]) continue;
        int fv;
        if (ltp_dock_param(f, o, fv)) return f;
    }
    return -1;
}

// [hipass] En mode HiPass (hors blind), un reglage de parametre va DANS LE FADER (comme HiPass pour
// l'intensite) : celui qui a la main sur l'output, sinon le dernier fader bouge a la main.
// Seulement un dock "circuits". true = ecrit dans le fader (ne pas toucher la scene).
bool hipass_write_devval(int o, int v)
{
    if (!index_do_hipass || index_blind == 1 || o < 1 || o > 513) return false;
    int f = ltp_owner_of(o);
    if (f < 0) f = last_fader_touched;
    if (f < 0 || f > 47) return false;
    int d = dock_used_by_fader_is[f];
    if (d < 0 || d > 5 || DockTypeIs[f][d] != 0) return false;
    if (v < 0) v = 0;
    if (v > 65535) v = 65535;
    FaderDock_devval[f][d][o] = (unsigned short)v;
    FaderDock_devmask[f][d][o] = 1;
    return true;
}

// [LTP faders] Valeur de SCENE de l'output o (gel, fondu du sequentiel), sans les faders.
unsigned short ltp_scene_devval(int o)
{
    if (o < 1 || o > 513) return 0;
    if (devval_frozen[o]) return devval_freeze_val[o];
    int from = output_devval[o], to = devval_preset[o];
    int v = from + (int)((long long)(to - from) * niveauX2 / wc::LVL_MAX);
    if (v < 0) v = 0;
    if (v > 65535) v = 65535;
    return (unsigned short)v;
}

// [LTP faders] Etat d'un dock pour l'affichage : 0 = pas de parametres de devices,
// 1 = porte des parametres mais le fader n'a pas la main, 2 = le fader a la main sur au moins un.
static bool ltp_owns_any[48];
int ltp_dock_state(int f, int d)
{
    if (f < 0 || f > 47 || d < 0 || d > 5) return 0;
    bool has = false;
    if (DockTypeIs[f][d] == 0) {
        for (int o = 1; o < 514 && !has; o++) if (FaderDock_devmask[f][d][o]) has = true;
    } else if (DockTypeIs[f][d] == 5) {
        int m = DockHasMem[f][d];
        if (m >= 0 && m <= 9999)
            for (int o = 1; o < 514 && !has; o++) { int c = ltp_out_circ[o]; if (c > 0 && c < 513 && Memoires[m][c] > 0) has = true; }
    }
    if (!has) return 0;
    return (d == dock_used_by_fader_is[f] && ltp_owns_any[f]) ? 2 : 1;
}

static void ltp_faders_prepare()
{
    if (!ltp_init) {
        memset(ltp_fader_act, 0, sizeof(ltp_fader_act));
        memset(ltp_fader_prev_lvl, 0, sizeof(ltp_fader_prev_lvl));
        for (int f = 0; f < 48; f++) ltp_fader_prev_dock[f] = -1;
        memset(ltp_manual_seq, 0, sizeof(ltp_manual_seq));
        memcpy(ltp_shadow, output_devval, sizeof(ltp_shadow));
        ltp_init = true;
    }
    // 0a. output de parametre -> circuit de son device (docks "memoire")
    memset(ltp_out_circ, 0, sizeof(ltp_out_circ));
    for (size_t fx = 0; fx < wc_patch.size(); fx++) {
        if (wc_patch[fx].channels.empty()) continue;
        int c = (int)wc_patch[fx].channels[0].circuit;
        for (size_t k = 0; k < wc_patch[fx].channels.size(); k++) {
            const wc::Channel& ch = wc_patch[fx].channels[k];
            if (ch.attribute == wc::ATTR_DIMMER) continue;
            int o = (int)ch.coarse_addr;
            if (o > 0 && o < 514) ltp_out_circ[o] = c;
        }
    }
    // 0. [hipass] dernier fader bouge a la main (un fader anime par son LFO / cycle ne compte pas)
    {
        static unsigned short prev_lvl[48];
        static bool prev_init = false;
        for (int f = 0; f < 48; f++) {
            if (prev_init && Fader[f] != prev_lvl[f] && lfo_mode_is[f] == 0 && !lfo_cycle_is_on[f])
                last_fader_touched = f;
            prev_lvl[f] = Fader[f];
        }
        prev_init = true;
    }
    // 1. faders actifs, date de prise de main
    for (int f = 0; f < 48; f++) {
        int d = dock_used_by_fader_is[f];
        unsigned short lvl = FaderIsFlash[f] ? (unsigned short)wc::LVL_MAX : Fader[f];
        bool ok = f < core_user_define_nb_faders && d >= 0 && d < 6 && lvl > 0 &&
                  fader_mode_with_buffers[f] == 0 && (DockTypeIs[f][d] == 0 || DockTypeIs[f][d] == 5);   // circuits ou memoire
        if (ok) {
            if (ltp_fader_prev_lvl[f] == 0 || ltp_fader_prev_dock[f] != d || ltp_fader_act[f] == 0)
                ltp_fader_act[f] = ++ltp_seq;
        } else {
            ltp_fader_act[f] = 0;
        }
        ltp_fader_prev_lvl[f] = ok ? lvl : 0;
        ltp_fader_prev_dock[f] = d;
    }
    // 2. liste triee (insertion) des faders qui ont la main : posterieurs au dernier GO
    ltp_list_n = 0;
    for (int f = 0; f < 48; f++) {
        if (ltp_fader_act[f] == 0 || ltp_fader_act[f] <= ltp_go_seq) continue;
        int k = ltp_list_n++;
        while (k > 0 && ltp_fader_act[ltp_list[k - 1]] > ltp_fader_act[f]) {
            ltp_list[k] = ltp_list[k - 1]; ltp_list_lvl[k] = ltp_list_lvl[k - 1]; k--;
        }
        ltp_list[k] = f;
        ltp_list_lvl[k] = FaderIsFlash[f] ? (unsigned short)wc::LVL_MAX : Fader[f];
    }
    // 2b. [affichage] faders qui ont la main sur au moins un output
    memset(ltp_owns_any, 0, sizeof(ltp_owns_any));
    if (ltp_list_n > 0) for (int o = 1; o < 514; o++) { int w = ltp_owner_of(o); if (w >= 0) ltp_owns_any[w] = true; }
    // 3. debut de GO : les valeurs prises par les faders deviennent le depart du fondu, puis le GO prend la main
    if (niveauX2 > 0 && ltp_prev_niveauX2 == 0) {
        if (ltp_list_n > 0) {
            for (int o = 1; o < 514; o++) {
                int v = ltp_apply(o, output_devval[o]);
                if (v < 0) v = 0;
                if (v > 65535) v = 65535;
                output_devval[o] = (unsigned short)v;
            }
        }
        ltp_go_seq = ++ltp_seq;
        ltp_list_n = 0;
        memcpy(ltp_shadow, output_devval, sizeof(ltp_shadow));
    }
    ltp_prev_niveauX2 = niveauX2;
    // 4. hors fondu : un output_devval modifie depuis l'image precedente = reglage manuel (ou rappel)
    if (niveauX2 == 0) {
        for (int o = 1; o < 514; o++) {
            if (output_devval[o] != ltp_shadow[o]) { ltp_manual_seq[o] = ++ltp_seq; ltp_shadow[o] = output_devval[o]; }
        }
    }
}

int Merger() {
    // rafraichissement visuel, pour pb de synchro entre calculs et rapidité affichage mis en amont d une frame
    for (int i = 1; i < 514; i++) {
        buffer_affichage_valeurs_sequenciel[i] = bufferSequenciel[i];
    }

    if (core_do_calculations[1] == 1) {
        Merger_Sequenciel();
    }
    if (core_do_calculations[0] == 1) {
        calculs_etats_faders_et_contenus(); // contenus fader par fader
        Merger_Faders();                    // buffer fader general
    }

    // go/pause channels hors GO : bloquer faders et saisie pour cohérence affichage/sortie
    if (index_go == 0 && index_pause == 0) {
        if (go_channel_is > 0 && go_channel_is < 513) {
            bufferSaisie[go_channel_is] = 0;
            bufferFaders[go_channel_is] = 0;
        }
        if (pause_channel_is > 0 && pause_channel_is < 513) {
            bufferSaisie[pause_channel_is] = 0;
            bufferFaders[pause_channel_is] = 0;
        }
    }

    ltp_faders_prepare();   // [LTP faders]
    int circrootpatch = 0;
    for (int i = 1; i < 514; i++) {
        std::map<int, unsigned char>::const_iterator frz = freeze_levels.find(i);
        if (frz == freeze_levels.end())   // circuit non gele
        {
            // MergerArray[i]=bufferSequenciel[i]>?bufferFaders[i];
            MergerArray[i] = Tmax(bufferSequenciel[i], bufferFaders[i]);
            // MASTER
            if (Channels_excluded_from_grand_master[i] == 0) {
                // [GM 16 bit] arithmetique ENTIERE : a niveauGMaster=65535 identite exacte (preserve le fin)
                MergerArray[i] = (int)((long long)(MergerArray[i]) * niveauGMaster / wc::LVL_MAX);// [16 bit] long long : evite overflow 32 bit (65535*65535)
            }
        }
        else                              // circuit gele : niveau fige
        {
            MergerArray[i] = wc::dmx8_to_lvl(frz->second);   // [2c-2B] freeze 8 bit -> 16 bit
        }

        // go et pause channel
        if (index_go == 1 && index_pause == 0 && go_channel_is > 0 && go_channel_is < 513) {
            bufferSequenciel[go_channel_is] = (unsigned short)(wc::LVL_MAX * alpha_blinker);   // [2c-2B] 16 bit
            MergerArray[go_channel_is] = (unsigned short)(wc::LVL_MAX * alpha_blinker);
        }

        if (index_go == 1 && index_pause == 1 && pause_channel_is > 0 && pause_channel_is < 513) {
            bufferSequenciel[pause_channel_is] = (unsigned short)(wc::LVL_MAX * alpha_blinker);   // [2c-2B] 16 bit
            MergerArray[pause_channel_is] = (unsigned short)(wc::LVL_MAX * alpha_blinker);
        }

        if (index_go == 0 && index_pause == 0) {
            if (go_channel_is > 0 && go_channel_is < 513) {
                bufferSequenciel[go_channel_is] = 0;
                MergerArray[go_channel_is] = 0;
            }
            if (pause_channel_is > 0 && pause_channel_is < 513) {
                bufferSequenciel[pause_channel_is] = 0;
                MergerArray[pause_channel_is] = 0;
            }
        }

        // Patch + rendu de l'output i via wc::Channel.
        // [Phase 2b] is_fine[i] : l'output est le LSB d'un canal 16 bit -> ecrit par son
        // coarse, on ne le rend pas separement.
        if (!is_fine[i]) {
            circrootpatch = Patch[i];

            // [devices] attribut de l'output (Dimmer -> rendu legacy ; Color/Pan/Tilt -> lineaire).
            // Garde : ATTR_NONE (tableau non encore regenere) retombe sur Dimmer = comportement historique.
            uint8_t out_attr = output_attribute[i];
            if (out_attr == wc::ATTR_NONE) out_attr = wc::ATTR_DIMMER;

            // [devices] SOURCE du niveau 16 bit :
            //   - Dimmer  : intensite du circuit patche (MergerArray, pilotee par circuits/cues/faders) ;
            //   - autre attribut (Pan/Tilt/RGBW/Zoom/Shutter...) : CROSSFADE LTP entre le plateau/live
            //     (output_devval, regle par la fenetre Control Fixtures) et la cue entrante (devval_preset,
            //     charge par refresh_mem_onpreset), pilote par niveauX2 (fraction fade-in). A niveauX2=0 :
            //     output_devval (live) ; a 65535 : cible -> les tetes mobiles fondent avec la cue.
            //     1 device = 1 circuit : les attributs non-Dimmer ne consomment PAS de circuit.
            // [2c-2B] pleine echelle 16 bit (x257) ; DmxBlockPatch garde le MSB 8 bit.
            unsigned short lvl16;
            if (out_attr == wc::ATTR_DIMMER) {
                lvl16 = MergerArray[circrootpatch];
            } else if (devval_frozen[i]) {
                lvl16 = devval_freeze_val[i];   // [devices] attribut gele : ni cue, ni fondu, ni molette
            } else {
                int from = output_devval[i];
                int to   = devval_preset[i];
                int v = from + (int)((long long)(to - from) * niveauX2 / wc::LVL_MAX);
                if (ltp_list_n > 0) v = ltp_apply(i, v);   // [LTP faders] faders qui ont la main
                if (v < 0)     v = 0;
                if (v > 65535) v = 65535;
                lvl16 = (unsigned short)v;
            }
            DmxBlockPatch[i] = wc::lvl_to_dmx8(lvl16);

            if (output_fine[i] != 0) {
                // [Phase 2b] canal 16 bit : i = coarse (MSB), output_fine[i] = fine (LSB).
                // value = niveau 16 bit REEL : coarse et fine distincts des que la saisie/molette
                // fine (Ctrl) ou le crossfade apportent de la resolution sous l'octet fort.
                wc_outputs[i].attribute   = out_attr;
                wc_outputs[i].resolution  = wc::RES_16BIT;
                wc_outputs[i].coarse_addr = (uint16_t)i;
                wc_outputs[i].fine_addr   = (uint16_t)output_fine[i];
                wc_outputs[i].value       = lvl16;
                wc_outputs[i].render(DmxBlock, curve_report);
            }
            else if (curves[i] >= 0 && curves[i] < 16) {
                // 8 bit : Dimmer = 255 - courbe ; parametre device = lineaire (cf. Channel::render).
                wc_outputs[i].attribute   = out_attr;
                wc_outputs[i].resolution  = wc::RES_8BIT;
                wc_outputs[i].coarse_addr = (uint16_t)i;
                wc_outputs[i].fine_addr   = 0;
                wc_outputs[i].curve       = (uint8_t)curves[i];
                wc_outputs[i].value       = lvl16;
                wc_outputs[i].render(DmxBlock, curve_report);
            }
        }

        // check channel override la sortie
        if (index_patch_overide == 1) {
            if (patch_overide[i] == 1) {
                DmxBlock[i] = dimmer_check_level;
            } // 75%
        }
    }
    return (0);
}
////////////////////////////////////////////////////////////////////////////////
int load_dmx_conf() {
    FILE *cfg_file = NULL;
    char read_buff[512];

    char motcleinterfaceis[24];
    // sab 02/03/2014 unused var int it=0;
    cfg_file = fopen("user/config_dmx.txt", "rt");
    if (!cfg_file) {
        printf("\nPb à ouverture de config_dmx.txt\n");
        return 1;
    }

    // premiere ligne les args
    if (!fgets(read_buff, sizeof(read_buff), cfg_file)) {
        sprintf(string_save_load_report[idf], "! config_dmx.txt");
        return 1;
    }
    // sab 02/03/2014 IMPACT
    fscanf(cfg_file, "%s\n", motcleinterfaceis);
    fscanf(cfg_file, "%d / %d / %d / %d /\n", &dmx_interface_active[1], &dmx_interface_active[2],
           &dmx_interface_active[3], &dmx_interface_active[4]);

    fclose(cfg_file);

    // backward compat: if keyword line parsed (old format), use it
    if (dmx_interface_active[1] == 0 && dmx_interface_active[2] == 0 && dmx_interface_active[3] == 0 &&
        dmx_interface_active[4] == 0) {
        if (strcmp(motcleinterfaceis, "ART-NET") == 0) {
            dmx_interface_active[1] = 1;
        } else if (strcmp(motcleinterfaceis, "ENTTEC-OPEN-DMX") == 0) {
            dmx_interface_active[2] = 1;
        } else if (strcmp(motcleinterfaceis, "ENTTEC-PRO") == 0) {
            dmx_interface_active[3] = 1;
        } else if (strcmp(motcleinterfaceis, "SUNLITE") == 0) {
            dmx_interface_active[4] = 1;
        }
    }
    myDMXinterfaceis = 0;
    for (int i = 1; i <= 4; i++) {
        if (dmx_interface_active[i]) {
            myDMXinterfaceis = i;
            break;
        }
    }

    return (0);
}

int Save_my_dmx_conf() {

    char motcleinterface[24];
    if (myDMXinterfaceis == 1) {
        sprintf(motcleinterface, "ART-NET");
    } else if (myDMXinterfaceis == 2) {
        sprintf(motcleinterface, "ENTTEC-OPEN-DMX");
    } else if (myDMXinterfaceis == 3) {
        sprintf(motcleinterface, "ENTTEC-PRO");
    } else if (myDMXinterfaceis == 4) {
        sprintf(motcleinterface, "SUNLITE");
    } else {
        sprintf(motcleinterface, "NONE");
    }
    FILE *fp;
    char rep_conf_dmx[256];
    sprintf(rep_conf_dmx, "%s/user/config_dmx.txt", mondirectory);
    if ((fp = fopen(rep_conf_dmx, "w"))) {
        fprintf(fp, "#arguments: dmxkeyword (legacy) / active interfaces: artnet / enttecopen / enttecpro / sunlite\n");
        fprintf(fp, "%s\n", motcleinterface);
        fprintf(fp, "%d / %d / %d / %d /\n", dmx_interface_active[1], dmx_interface_active[2], dmx_interface_active[3],
                dmx_interface_active[4]);
    }
    fclose(fp);
    if (dmx_interface_active[1]) {
        save_artnet_conf();
    }

    sprintf(string_Last_Order, ">>Saved DMX configuration");
    return (0);
}

int Receive_DMX_IN() {
    if (dmx_interface_active[4]) // sunlite
    {
        Receive_sunlite_dmxIN();
    }

    else if (index_init_EnttecPROIN_ok == 1 && !dmx_interface_active[4]) {
        // memset(dmxIN,0,513);
        resIn = Enttec_Pro_ReceiveData(SET_DMX_RX_MODE, dmxIN, 513); // etait en 513
        if (resIn < 0) {
            sprintf(string_Last_Order, "DMX IN from ENTTEC PRO  FAILED");
        }
    }

    return (0);
}
