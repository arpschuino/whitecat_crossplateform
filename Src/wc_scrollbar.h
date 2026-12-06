#pragma once
// ============================================================================
// wc_scrollbar.h — ascenseur vertical reutilisable (fond noir, fleches ^ v, pouce a glisser, molette).
// Extrait de la fenetre Save (saves_menu.cpp) pour servir a toutes les fenetres.
// A inclure APRES wc_tus.h (Rect, Vec2D, couleurs, mouse_*, window_focus_id, wheel_used_by_window).
//
// Usage par frame :
//   wc_scrollbar_draw (bx, by, bar_h, line_pos, total, visible, dragging);
//   wc_scrollbar_wheel(win, zone_x, zone_y, zone_w, zone_h, &line_pos, total, visible, &last_z);
//   wc_scrollbar_logic(win, bx, by, bar_h, &line_pos, total, visible, &dragging, &start_y, &start_scroll);
// Le flag <dragging> doit etre remis a 0 au relachement de la souris (MAIN.cpp, bloc mouse up).
// ============================================================================

static const int WC_SCROLLBAR_W = 14;

// Rendu : fond + fleche haut + fleche bas + pouce. Rien si tout tient (total <= visible).
static inline void wc_scrollbar_draw(int bx, int by, int bar_h, int line_pos, int total, int visible, bool dragging)
{
    if (total <= visible) return;
    const int bar_w = WC_SCROLLBAR_W;
    int max_scroll = total - visible; if (max_scroll < 0) max_scroll = 0;
    Rect Bar(Vec2D(bx, by), Vec2D(bar_w, bar_h));
    Bar.SetRoundness(3);
    Bar.Draw(Rgba(0, 0, 0));
    Rect ArrowUp(Vec2D(bx + 1, by), Vec2D(bar_w - 2, bar_w));
    ArrowUp.SetRoundness(2);
    ArrowUp.Draw(line_pos > 0 ? CouleurGrisAnthracite : CouleurFond);
    petitpetitchiffre.Print("^", bx + 4, by + 10);
    Rect ArrowDown(Vec2D(bx + 1, by + bar_h - bar_w), Vec2D(bar_w - 2, bar_w));
    ArrowDown.SetRoundness(2);
    ArrowDown.Draw(line_pos < max_scroll ? CouleurGrisAnthracite : CouleurFond);
    petitpetitchiffre.Print("v", bx + 4, by + bar_h - bar_w + 10);
    int track_h = bar_h - 2 * bar_w;
    int thumb_h = (total > 0) ? (track_h * visible / total) : track_h;
    if (thumb_h < 10) thumb_h = 10;
    if (thumb_h > track_h) thumb_h = track_h;
    int thumb_y = by + bar_w + (max_scroll > 0 ? line_pos * (track_h - thumb_h) / max_scroll : 0);
    if (thumb_y < by + bar_w) thumb_y = by + bar_w;
    if (thumb_y + thumb_h > by + bar_h - bar_w) thumb_y = by + bar_h - bar_w - thumb_h;
    Rect Thumb(Vec2D(bx + 2, thumb_y), Vec2D(bar_w - 4, thumb_h));
    Thumb.SetRoundness(3);
    Thumb.Draw(dragging ? CouleurGrisAnthracite : CouleurGrisAnthracite.WithAlpha(0.7));
}

// Clic sur les fleches (1 ligne) et glisser du pouce. Fenetre <win> doit avoir le focus.
static inline void wc_scrollbar_logic(int win, int bx, int by, int bar_h, int* line_pos, int total, int visible,
                                      bool* dragging, int* drag_start_y, int* drag_start_scroll)
{
    if (total <= visible) { *line_pos = 0; return; }
    const int bar_w = WC_SCROLLBAR_W;
    int max_scroll = total - visible; if (max_scroll < 0) max_scroll = 0;
    if (*line_pos > max_scroll) *line_pos = max_scroll;
    int track_h = bar_h - 2 * bar_w;
    int thumb_h = (total > 0) ? (track_h * visible / total) : track_h;
    if (thumb_h < 10) thumb_h = 10;
    if (thumb_h > track_h) thumb_h = track_h;

    if (*dragging) {
        int delta = mouse_y - *drag_start_y;
        int travel = track_h - thumb_h;
        if (travel > 0) {
            int new_scroll = *drag_start_scroll + delta * max_scroll / travel;
            if (new_scroll < 0) new_scroll = 0;
            if (new_scroll > max_scroll) new_scroll = max_scroll;
            *line_pos = new_scroll;
        }
    } else if (window_focus_id == win && mouse_button == 1 && mouse_released == 0) {
        int thumb_y = by + bar_w + (max_scroll > 0 ? *line_pos * (track_h - thumb_h) / max_scroll : 0);
        if (thumb_y < by + bar_w) thumb_y = by + bar_w;
        if (thumb_y + thumb_h > by + bar_h - bar_w) thumb_y = by + bar_h - bar_w - thumb_h;
        if (mouse_x > bx && mouse_x < bx + bar_w && mouse_y > by && mouse_y < by + bar_w) {
            if (*line_pos > 0) (*line_pos)--;
            mouse_released = 1;
        }
        else if (mouse_x > bx && mouse_x < bx + bar_w && mouse_y > by + bar_h - bar_w && mouse_y < by + bar_h) {
            if (*line_pos < max_scroll) (*line_pos)++;
            mouse_released = 1;
        }
        else if (mouse_x > bx && mouse_x < bx + bar_w && mouse_y > thumb_y && mouse_y < thumb_y + thumb_h) {
            *dragging = 1;
            *drag_start_y = mouse_y;
            *drag_start_scroll = *line_pos;
        }
    }
}

// Molette sur la zone de la liste : fait defiler line_pos (et ne pilote pas les circuits selectionnes).
static inline void wc_scrollbar_wheel(int win, int area_x, int area_y, int area_w, int area_h,
                                      int* line_pos, int total, int visible, int* last_z)
{
    int max_scroll = total - visible; if (max_scroll < 0) max_scroll = 0;
    if (window_focus_id == win &&
        mouse_x >= area_x && mouse_x <= area_x + area_w &&
        mouse_y >= area_y && mouse_y <= area_y + area_h)
    {
        wheel_used_by_window = 1;
        int wdelta = mouse_z - *last_z;
        if (wdelta != 0) {
            *line_pos -= wdelta;
            if (*line_pos < 0) *line_pos = 0;
            if (*line_pos > max_scroll) *line_pos = max_scroll;
            wc_request_refresh();
        }
    }
    *last_z = mouse_z;
}
