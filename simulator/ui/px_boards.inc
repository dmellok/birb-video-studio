/* One touch surface per board. A 216-unit square divides evenly into 3 and 8.
 * Keep selection local. Only completed, legal moves ever go to the room. */
static int seat_art(int kind, int seat)
{
    if (kind>=PX_GAME_SONAR) return PIXEON_BOXES_SEAT_0+seat;
    return (kind == PX_GAME_CHESS ? PIXEON_WHITE_KING + 6 * seat : PIXEON_CROSSED_TWIGS + seat);
}

static void stamp(lv_layer_t *l, int id, int x, int y, int scale)
{
    px_art_draw(l, id, 0, x - 8*scale, y - 8*scale, scale, false);
}

static void corners(lv_layer_t *l, int x, int y, int side, int thick)
{
    int t = U(thick), len = U(7);
    for (int i = 0; i < 4; i++) {
        int a = x + (i&1 ? side-t : 0), b = y + (i&2 ? side-t : 0);
        int u = x + (i&1 ? side-len : 0), v = y + (i&2 ? side-len : 0);
        px_fill(l, u, b, u+len-1, b+t-1, PX_BLACK);
        px_fill(l, a, v, a+t-1, v+len-1, PX_BLACK);
    }
}

#include "px_social.inc"

static int chess_pos(int seat, int row, int col)
{
    return seat ? row*8+7-col : (7-row)*8+col;
}

static void eight_draw(lv_layer_t *l, const px_game_t *g, int x, int y)
{
    const px_board_t *f = &g->four;
    bool mine = px_game_my_turn(g);
    int side = U(27);
    for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) {
        int a = x + side*c, b = y + side*r;
        int p = chess_pos(g->seat,r,c);
        lv_area_t square = {a,b,a+side-1,b+side-1};
        if ((r+c)&1) px_shade(l,&square);
        int v = px_chess_piece(f,p);
        bool active = mine && ui.selected >= 0;
        bool target = active && px_board_legal(f,g->kind,px_chess_move(ui.selected,p,0));
        int cx = a+side/2, cy = b+side/2;
        if (v) {
            int id = PIXEON_WHITE_PAWN + (v&7)-1 + 6*(v>>3);
            stamp(l,id,cx,cy,px_s*3/2);
        } else if (target) {
            lv_area_t dot = {cx-U(4),cy-U(4),cx+U(4)-1,cy+U(4)-1};
            px_frame(l,&dot,3,PX_WHITE,PX_BLACK);
        }
        if ((active && ui.selected == p) ||
            (v == PX_KING+8*f->turn && px_chess_check(f))) {
            px_fill(l,a,b,square.x2,b+U(2)-1,PX_BLACK);
            px_fill(l,a,square.y2-U(2)+1,square.x2,square.y2,PX_BLACK);
            px_fill(l,a,b,a+U(2)-1,square.y2,PX_BLACK);
            px_fill(l,square.x2-U(2)+1,b,square.x2,square.y2,PX_BLACK);
        } else if (target && v) corners(l,a,b,side,3);
        else if (!active && f->moves && (f->last_col == p || px_chess_from(f) == p))
            corners(l,a,b,side,1);
    }
}

static void board_draw(lv_event_t *e)
{
    lv_layer_t *l=lv_event_get_layer(e);
    lv_area_t rect;
    lv_obj_get_coords(lv_event_get_target_obj(e),&rect);
    int x=rect.x1+U(2), y=rect.y1+U(2);
    const px_game_t *g=ui.play==PLAY_BOARD?&city_match:NULL;
    if(!g)for (int i=0; i<px_model()->game_count; i++)
        if (px_model()->games[i].session==ui.game_session) g=&px_model()->games[i];
    if (!g) return;
    const px_board_t *f=&g->four;
    switch (g->kind) {
    case PX_GAME_SONAR: sonar_draw(l,g,x,y); break;
    case PX_GAME_BOXES: boxes_draw(l,f,x,y); break;
    case PX_GAME_REVERSI: reversi_draw(l,g,x,y); break;
    case PX_GAME_PAIRS: pairs_draw(l,f,x,y); break;
    case PX_GAME_DUET: duet_draw(l,f,x,y); break;
    case PX_GAME_QUILT: quilt_draw(l,f,x,y); break;
    case PX_GAME_TRIO:
        for (int p=0;p<9;p++) {
            int r=p/3,c=p%3,a=x+U(c*72),b=y+U(r*72),v=px_board_at(f,p);
            if (r) px_fill(l,a,b-U(1),a+U(72)-1,b+U(1)-1,PX_BLACK);
            if (c) px_fill(l,a-U(1),b,a+U(1)-1,b+U(72)-1,PX_BLACK);
            for (int k=0;k<3 && f->state==PX_FOUR_WON;k++)
                if (f->line[k][0]==r && f->line[k][1]==c) {
                    lv_area_t win={a+U(2),b+U(2),a+U(70)-1,b+U(70)-1};
                    px_shade(l,&win);
                }
            if (v) stamp(l,seat_art(g->kind,v-1),a+U(36),b+U(36),px_s*3);
            if (p==f->last_col && f->state==PX_FOUR_OPEN) corners(l,a+U(4),b+U(4),U(64),2);
        }
        break;
    case PX_GAME_CHESS:
        if (ui.promote_to>=0) {
            eight_draw(l,g,x,y);
            px_fill(l,x,y+U(57),x+U(216)-1,y+U(160)-1,PX_BLACK);
            px_fill(l,x,y+U(59),x+U(216)-1,y+U(158)-1,PX_WHITE);
            for (int k=0;k<4;k++) {
                int a=x+U(k*54);
                lv_area_t choice={a+U(1),y+U(82),a+U(53)-1,y+U(134)-1};
                px_frame(l,&choice,3,PX_BLACK,PX_WHITE);
                stamp(l,PIXEON_WHITE_QUEEN+6*g->seat-k,a+U(27),y+U(108),3*px_s);
            }
            break;
        }
        eight_draw(l,g,x,y); break;
    }
}

static void board_tap(lv_event_t *e)
{
    int i=px_ui_open_game();
    if ((ui.play!=PLAY_BOARD&&i<0)||!lv_indev_active()) return;
    const px_game_t *g=ui.play==PLAY_BOARD?&city_match:&px_model()->games[i];
    if (!px_game_my_turn(g) && g->kind!=PX_GAME_SONAR && g->kind!=PX_GAME_DUET) return;
    lv_obj_t *o=lv_event_get_target_obj(e);
    lv_area_t a;
    lv_point_t tap;
    lv_obj_get_coords(o,&a);
    lv_indev_get_point(lv_indev_active(),&tap);
    int x=(tap.x-a.x1)/px_s-2, y=(tap.y-a.y1)/px_s-2;
    if (x<0 || x>=216 || y<0 || y>=216) return;
    switch (g->kind) {
    default: social_tap(g,x,y); break;
    case PX_GAME_TRIO: play_at(y/72*3+x/72); break;
    case PX_GAME_CHESS: {
        if (ui.promote_to>=0) {
            if (y>=81 && y<135) play_at(px_chess_move(ui.selected,ui.promote_to,x/54));
            else { ui.promote_to=-1; go_play(); }
            break;
        }
        int p=chess_pos(g->seat,y/27,x/27), v=px_chess_piece(&g->four,p);
        if (v && (v>>3)==g->seat) {
            bool mobile=false;
            for (int j=0;j<64 && !mobile;j++)
                mobile=px_board_legal(&g->four,g->kind,px_chess_move(p,j,0));
            ui.selected=(!mobile || ui.selected==p) ? -1 : p;
            go_play();
        } else if (ui.selected>=0) {
            int move=px_chess_move(ui.selected,p,0);
            if (!px_board_legal(&g->four,g->kind,move)) return;
            if ((px_chess_piece(&g->four,ui.selected)&7)==PX_PAWN && (p<8 || p>=56)) {
                ui.promote_to=p;
                go_play();
            } else play_at(move);
        }
        break;
    }
    }
}

static int show_board(const px_game_t *g, int available)
{
    lv_obj_t *board=box(ui.body,K_BUBBLE,NULL);
    int h=U(222);
    lv_obj_set_size(board,h,h);
    lv_obj_set_pos(board,(ui.W-h)/2+U(1),U(36));
    lv_obj_add_event_cb(board,board_draw,LV_EVENT_DRAW_MAIN,NULL);
    if (g->kind==PX_GAME_SONAR) {
        for (int i=0;i<2;i++) {
            lv_obj_t *tab=button(board,-1,px_tr(i ? S_MY_BOATS : S_TARGETS),U(106),U(23),
                                 i==ui.fleet_home ? BTN_MAIN : BTN_OUTLINE,NULL,NULL);
            lv_obj_set_pos(tab,U(3+108*i),U(2));
            lv_obj_set_clickable(tab,false);
        }
    }
    if (px_game_my_turn(g) || g->kind==PX_GAME_SONAR || g->kind==PX_GAME_DUET) {
        lv_obj_set_clickable(board,true);
        lv_obj_add_event_cb(board,board_tap,LV_EVENT_CLICKED,NULL);
    }
    if (ui.promote_to >= 0) {
        lv_obj_align(label(board,px_tr(S_PROMOTE)),LV_ALIGN_TOP_MID,0,U(62));
        lv_obj_align(label(board,px_tr(S_CANCEL)),LV_ALIGN_TOP_MID,0,U(139));
        return h;
    }
    if (available < h+U(64+4)+LH || g->gave_up) return h;
    px_str_t hint;
    switch (g->kind) {
    case PX_GAME_SONAR: hint=S_SONAR_HELP; break;
    case PX_GAME_BOXES: hint=S_BOXES_HELP; break;
    case PX_GAME_REVERSI: hint=S_REVERSI_HELP; break;
    case PX_GAME_PAIRS: hint=S_PAIRS_HELP; break;
    case PX_GAME_DUET: hint=S_DUET_HELP; break;
    case PX_GAME_QUILT: hint=S_QUILT_HELP; break;
    case PX_GAME_TRIO: hint=S_TRIO_HELP; break;
    case PX_GAME_CHESS:
        hint=g->four.state==PX_FOUR_WON?S_MATE:
             px_chess_check(&g->four)?S_CHECK:ui.selected>=0?S_PICK_SQUARE:S_PICK_PIECE;
        break;
    default: return h;
    }
    if ((g->state==PX_PLAY_OVER && hint!=S_MATE) ||
        (!px_game_my_turn(g) && hint==S_PICK_PIECE)) return h;
    if (!px_game_my_turn(g) && (g->kind==PX_GAME_REVERSI || px_game_shared(g->kind))) return h;
    const char *line=px_tr(hint);
    char progress[96];
    if (px_game_shared(g->kind)) {
        bool pairs=g->kind==PX_GAME_PAIRS;
        snprintf(progress,sizeof progress,"%s   %d/%d",line,pairs ? px_board_score(&g->four,g->kind,0) : g->four.moves,
                 pairs ? 8 : g->kind==PX_GAME_DUET ? 16 : 25);
        if (text_w(progress)<=ui.W-U(4)) line=progress;
    }
    if (text_w(line)>ui.W-U(4)) return h;
    lv_obj_t *help=label(ui.body,line);
    lv_obj_align(help,LV_ALIGN_TOP_MID,0,U(40)+h);
    return h+U(4)+LH;
}
