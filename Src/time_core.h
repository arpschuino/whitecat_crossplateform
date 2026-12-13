#pragma once
int Chrono_Reset();
int Chrono_PlayPause();
int do_logical_Time_Window(int xtime, int ytime, int timerayon);

// [cadran Time] la valeur interne de la roue reste un angle 0..5.980005 (0 = valeur 0).
// A l'ecran la roue est un cadran d'horloge : 0 en haut, sens horaire, tour complet.
#include <cmath>
static const double WC_TIME_WHEEL_MAX = 5.980005;
static const double WC_TIME_PI = 3.14159265358979323846;
inline double wc_time_wheel_screen_angle(double a)
{ return a * (2.0 * WC_TIME_PI / WC_TIME_WHEEL_MAX) - WC_TIME_PI / 2.0; }
// position du curseur (rayon 100) sur le cadran pour l'angle interne a
inline void wc_time_wheel_point(double a, float* vx, float* vy)
{ double s = wc_time_wheel_screen_angle(a); *vx = (float)(cos(s) * 100.0); *vy = (float)(sin(s) * 100.0); }
