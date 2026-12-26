/* Copyright 2026 Kayden D'Mello. SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 * Optional birb.chat LVGL 9 adapter. Pass a persistent bc_view_t as user data.
 * For a 480 x 800 panel use a 480 x 692 object between the two bars. */
#pragma once
#include "big_city.h"
#include "px_draw.h"


static inline void bc_draw_event(lv_event_t *e)
{
    const bc_view_t *v=(const bc_view_t *)lv_event_get_user_data(e);
    lv_layer_t *l=lv_event_get_layer(e);
    lv_area_t a,clip;
    lv_obj_get_coords(lv_event_get_target_obj(e),&a);
    a.x2=LV_MIN(a.x2,a.x1+U(BC_WIDTH)-1);
    a.y2=LV_MIN(a.y2,a.y1+U(BC_HEIGHT)-1);
    uint8_t row[BC_WIDTH];
    if (px_direct(l,&a,&clip)) {
        if (clip.x1>clip.x2 || clip.y1>clip.y2) return;
        int prev=-1;
        for (int y=clip.y1;y<=clip.y2;y++) {
            int src=(y-a.y1)/px_s;
            if (src!=prev) bc_line(row,src,v,px_greys==2);
            prev=src;
            uint8_t *out=px_direct_row(l,clip.x1,y);
            for (int x=clip.x1;x<=clip.x2;x++) *out++=row[(x-a.x1)/px_s];
        }
        return;
    }
    /* Non-direct LVGL targets draw horizontal runs. */
    for (int j=0;j<BC_HEIGHT && a.y1+U(j)<=a.y2;j++) {
        bc_line(row,j,v,px_greys==2);
        for (int x=0;x<BC_WIDTH && a.x1+U(x)<=a.x2;) {
            uint8_t v8=row[x];
            int end=x+1;
            while (end<BC_WIDTH && row[end]==v8) ++end;
            px_fill(l,a.x1+U(x),a.y1+U(j),LV_MIN(a.x2,a.x1+U(end)-1),
                LV_MIN(a.y2,a.y1+U(j+1)-1),lv_color_make(v8,v8,v8));
            x=end;
        }
    }
}
