#include "px_direct.h"
#include "px_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A hollow two-tone ring on LVGL's top layer never becomes part of a drawing. */
static lv_obj_t *ring;
static bool marks;
bool px_direct_marking(void) { return marks; }
void px_direct_mark(bool down, int x, int y)
{
    if (!down || !marks) {
        if (ring) { lv_obj_delete(ring); ring = NULL; }
        return;
    }
    if (!ring) {
        ring = lv_obj_create(lv_layer_top());
        lv_obj_remove_style_all(ring);
        lv_obj_set_clickable(ring, false);
        lv_obj_set_scrollable(ring, false);
        lv_obj_set_size(ring, 44, 44);
        lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(ring, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(ring, 6, 0);
        lv_obj_set_style_border_color(ring, lv_color_black(), 0);
        lv_obj_set_style_outline_width(ring, 4, 0);
        lv_obj_set_style_outline_color(ring, lv_color_white(), 0);
    }
    lv_obj_set_pos(ring, x-22, y-22);
}
void px_direct_markers(bool enabled)
{
    marks = enabled;
    if (!marks) px_direct_mark(false,0,0);
}

typedef struct { char *buf; size_t len; } dump_t;
static void append(const char *line, void *ctx)
{
    dump_t *d = ctx;
    if (d->len + strlen(line) + 2 < 16384) d->len += sprintf(d->buf+d->len, "%s\n",line);
}

static int number(const char **p, int max)
{
    while (**p == ' ') (*p)++;
    if (**p < '0' || **p > '9') return -1;
    int n=0;
    do {
        n=n*10+*(*p)++-'0';
        if (n>max) return -1;
    } while (**p>='0' && **p<='9');
    return **p && **p!=' ' ? -1 : n;
}

/* No serial command dispatch. All interaction goes through the screen and its hit testing. */
size_t px_direct_command(const char *cmd, char *out, direct_path_t path, bool busy)
{
    if (!strcmp(cmd,"context")) {
        const px_model_t *m=px_model();
        int gi=px_ui_open_game();
        const px_game_t *g=gi>=0 ? &m->games[gi] : NULL;
        int i=g ? g->room : px_ui_open_room();
        const px_room_t *r=i>=0 && i<m->room_count ? &m->rooms[i] : NULL;
        return sprintf(out,"%u %d %u %lu %u %u %u %lu %u %u %u",m->face,r ? r->kind : -1,
            r ? r->face : 0,(unsigned long)(r ? r->sequence : 0),g ? g->kind : 0,g ? g->four.moves : 0,
            g && px_game_my_turn(g),(unsigned long)(g ? g->session : 0),g ? g->state : 0,g ? g->seat : 0,g ? g->other_face : 0);
    }
    if (!strcmp(cmd,"ui")) {
        dump_t d={out,0};
        px_ui_dump(append,&d);
        return d.len;
    }
    if (busy) return sprintf(out,"BUSY");
    if (!strcmp(cmd,"ready")) return sprintf(out,"OK");
    if (!strcmp(cmd,"markers on") || !strcmp(cmd,"markers off")) {
        px_direct_markers(!strcmp(cmd,"markers on"));
        return sprintf(out,"OK");
    }
    int xy[DIRECT_POINTS][2], n=0, hold=0;
    if (!strncmp(cmd,"press ",6)) {
        if (!cmd[6] || !px_ui_find(cmd+6,0,&xy[0][0],&xy[0][1])) return sprintf(out,"ERR missing control");
        n=1;
    } else if (!strncmp(cmd,"tap ",4) || !strncmp(cmd,"hold ",5) || !strncmp(cmd,"path ",5)) {
        const char *p=strchr(cmd,' ')+1;
        do {
            int x=number(&p,479), y=number(&p,799);
            if (x<0 || y<0 || n>=DIRECT_POINTS) return sprintf(out,"ERR coordinates");
            xy[n][0]=x; xy[n++][1]=y;
        } while (*p && cmd[0]=='p');
        if (cmd[0]=='h') hold=number(&p,3000);
        if (*p || hold<0 || (cmd[0]=='p' && n<2)) return sprintf(out,"ERR gesture");
    } else return sprintf(out,"ERR unsupported");
    if (n==1 && !hold && marks) hold=280;
    path(xy,n,hold);
    return sprintf(out,"OK");
}
