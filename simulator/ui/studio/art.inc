// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
/* Studio's pictures are ordinary art (assets/art/studio, tools/make_studio_art.py), drawn from the
 * art pack like every other picture. Without a pack they are blank and the labels beside them stay. */

/* Picture numbers used by the editor: instruments 0-7, kits 8-10, then these. */
enum { ST_ART_PRESET=11, ST_ART_PLAY=15, ST_ART_STOP, ST_ART_LOOP, ST_ART_UNDO,
       ST_ART_MIX, ST_ART_FILES, ST_ART_WAND, ST_ART_SEND, ST_MAESTRO };

/* The art id and frame of a picture number. Maestro's four frames are numbers ST_MAESTRO to ST_MAESTRO + 3. */
static int st_art_id(int pic,int *frame)
{
    *frame=pic>ST_MAESTRO ? pic-ST_MAESTRO : 0;
    return pic>=ST_MAESTRO ? PIXEON_STUDIO_MAESTRO : PIXEON_STUDIO_INSTRUMENT_KEYS+pic;
}
static int st_art_size(int pic)
{
    int frame,w,h;
    px_art_size(st_art_id(pic,&frame),frame,&w,&h);
    return w;
}
static void st_art_draw(lv_event_t *e)
{
    lv_obj_t *o=lv_event_get_target_obj(e);
    lv_area_t area;lv_obj_get_coords(o,&area);
    int pic=(int)(intptr_t)lv_event_get_user_data(e),frame;
    if (o==st.play_icon && st.playing) pic=ST_ART_STOP;
    if (o==st.performer && st.playing && st.beat>=0) pic=ST_MAESTRO+st.beat%4;
    int id=st_art_id(pic,&frame);
    bool invert=lv_color_brightness(lv_obj_get_style_text_color(o,LV_PART_MAIN))>127;
    px_art_draw(lv_event_get_layer(e),id,frame,area.x1,area.y1,lv_obj_get_width(o)/st_art_size(pic),invert);
}
static lv_obj_t *st_art(lv_obj_t *parent,int pic,int scale)
{
    lv_obj_t *o=plain(parent);
    int side=st_art_size(pic)*scale;
    lv_obj_set_size(o,side,side);
    lv_obj_add_event_cb(o,st_art_draw,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)pic);
    return o;
}
