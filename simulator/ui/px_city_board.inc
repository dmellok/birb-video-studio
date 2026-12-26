/* Big City is deliberately outside PX_ROOMS_MAX. List it in Chats without
 * adding link keys, send hooks, notifications, contacts or local history. */
enum { BC_HOME,BC_FEED,BC_WRITE,BC_GAMES,BC_REASONS,BC_CONFIRM,BC_EXIT,BC_PROFILE };
enum { BA_ENROL=20, BA_GAMES, BA_POST, BA_PUBLISH, BA_BACK, BA_OPTOUT,
       BA_CHANGE, BA_RELOAD, BA_PREV, BA_ALLOW, BA_AGAIN, BA_REPORT, BA_BLOCK,
       BA_NEXT, BA_TAKE, BA_STOP, BA_EXIT, BA_PROFILE, BA_NAME, BA_LOOK, BA_SAVE,
       BA_ROOM=50, BA_REASON=60, BA_FLAG=70, BA_OFFER=90 };
static struct {
    int page,nest,board,from,selected;
    uint8_t mask,pending,game[BC_SIZE],posts[4][BC_SIZE];
    unsigned count;
    bool consent,older,use_name,use_look,more,slow;
    uint8_t shared;
    char sending[BC_TEXT+1];
    int history;
    uint32_t cursor;
    int probe,probe_room;
    uint32_t last,watch_refill;
    unsigned watch_credit;
    bool legacy,watching;
    uint8_t deferred[BC_SIZE];
    char alias[13];
    const char *note;
} bc;
static const char *const squares[]={"~town-square","~makers","~games"};
static const char *const topics[]={"Meet the flock","Projects and ideas","Talk about games"};
static const char *(*bc_nest)(int);
static bool (*bc_send)(int,const uint8_t*);
void px_ui_city_transport(const char *(*nest)(int),bool (*submit)(int,const uint8_t*)){
    bc_nest=nest;bc_send=submit;
}
void px_ui_city_restore(int index,unsigned rooms,const char *alias){
    if(!bc_nest||!bc_nest(index)||!alias||!*alias)return;
    bc.shared=rooms&0xc0;bc.nest=index;bc.consent=true;bc.mask=rooms&7;
    snprintf(bc.alias,sizeof bc.alias,"%.12s",alias);
}
static bool bc_editing(void){
    return ui.play==PLAY_BOARD && bc.page==BC_WRITE && ui.field_label && !ui.overlay;
}
static void bc_act(lv_event_t *e);
static void bc_redraw(void){
    if(ui.play==PLAY_BOARD&&!ui.overlay&&!ui.locked)go_play();
}
static void bc_clear(void){
    bc.use_name=bc.use_look=bc.more=bc.older=false;bc.history=0;
    bc.legacy=bc.watching=bc.slow=false;
    bc.shared=0;memset(bc.sending,0,sizeof bc.sending);
    bc.mask=0;bc.consent=false;bc.count=0;bc.page=BC_HOME;
    memset(&city_match,0,sizeof city_match);memset(bc.alias,0,sizeof bc.alias);memset(board_draft,0,sizeof board_draft);
    memset(bc.posts,0,sizeof bc.posts);memset(bc.game,0,sizeof bc.game);
}
/* Only the waiting icon changes for a foreground round trip. A quiet
 * background read must never dirty the panel if the conversation is idle. */
static void bc_signal(void){
    if(ui.play==PLAY_BOARD&&!ui.locked&&!ui.overlay&&city_signal)
        lv_obj_set_hidden(city_signal,!bc.pending);
}
static void bc_latest(uint8_t *query){
    query[0]=BC_READ;query[1]=bc.board;query[2]=1;
    for(unsigned i=0;i<bc.count;i++)bc_set_id(query+4*i,bc_id(bc.posts[i]));
}
static void bc_request(int op,uint32_t id,int arg){
    uint8_t data[BC_SIZE]={0};
    data[0]=op;data[1]=op==BC_MOVE?bc.game[65]:bc.board;data[2]=arg;data[3]=(unsigned)arg>>8;
    bc_set_id(data,id);
    if(op==BC_OPT_IN){
        data[1]=bc.use_look?2:1;
        if(bc.use_name)memcpy(data+8,px_model()->name,strlen(px_model()->name));
        if(bc.use_look)memcpy(data+20,px_model()->outfit,6);
    }
    if(op==BC_READ){
        if(!id)bc_latest(data);
        else data[2]=2;
    }
    if(op==BC_PUBLISH){
        data[2]=1;
        if(bc.count&&!bc.older)bc_set_id(data,bc_id(bc.posts[0]));
        memcpy(bc.sending,board_draft,sizeof board_draft);
        board_draft[0]=0;
        memcpy(data+8,bc.sending,strlen(bc.sending));
    }
    bc.pending=op;bc.note=NULL;bc.slow=false;
    bc.history=0;bc.cursor=id;
    bc.last=lv_tick_get();
    if(op==BC_READ&&!id)bc.older=false;
    /* Replace a pending read immediately. Transports that cannot cancel it
     * still use the one-command fallback. */
    if(bc_send&&bc_send(bc.nest,data)){
        bc.probe=0;bc.watching=false;
    }else if(bc.probe){
        memcpy(bc.deferred,data,BC_SIZE);
    }else{
        bc.pending=0;
        if(op==BC_PUBLISH)memcpy(board_draft,bc.sending,sizeof board_draft);
        if(op==BC_QUIT){bc_clear();bc.note="Left locally. Nest unavailable.";}
        else bc.note="Nest unavailable. Try again.";
        if(op==BC_MOVE)memcpy(&city_match.four,bc.game+20,sizeof city_match.four);
    }
    bc_redraw();
}
/* Refresh only the visible live conversation or an outstanding turn.
 * Avoid replacing the keyboard or waking a sleeping device. A foreground
 * command can take priority without being confused with a poll result. */
static void bc_tick(lv_timer_t *t){
    (void)t;
    if(!bc_send||!bc.consent||ui.play!=PLAY_BOARD||ui.overlay||ui.locked||
       bc.pending||bc.probe)return;
    if(bc.slow){
        if(lv_tick_elaps(bc.last)<8000u)return;
    }else if(bc.legacy){
        if(lv_tick_elaps(bc.last)<(bc.page==BC_GAMES?1650u:2500u))return;
    }
    /* Let fast replies re-arm immediately. Limit sustained reads even if
     * the service replies instantly or the user switches screens quickly. */
    uint32_t credit=lv_tick_elaps(bc.watch_refill);
    if(!bc.watch_refill||credit>=4800)bc.watch_credit=4800;
    else if((bc.watch_credit+=credit)>4800)bc.watch_credit=4800;
    bc.watch_refill=lv_tick_get();
    if(!bc.legacy&&bc.watch_credit<1600)return;
    uint8_t query[BC_SIZE]={0};
    if((bc.page==BC_FEED||bc.page==BC_WRITE)&&!bc.older){
        bc_latest(query);
    }else if(bc.page==BC_GAMES&&(bc.game[2]==2||(bc.game[2]==3&&!px_game_my_turn(&city_match)))){
        query[0]=BC_LOBBY;
        if(bc.game[2]==3)query[2]=1;
        if(!bc.legacy)query[1]=bc.game[65];
        if(!bc.legacy||bc.game[2]==3)bc_set_id(query,bc_id(bc.game));
    }else return;
    bc.last=lv_tick_get();
    if(!bc.legacy)query[3]=BC_WATCH;
    if(bc_send(bc.nest,query)){
        bc.probe=query[0];bc.probe_room=bc.board;
        bc.watching=!bc.legacy;
        if(bc.watching)bc.watch_credit-=1600;
    }
}
/* Older replies fill the open conversation without holding up typing.
 * Never display text from a different room or overwrite a draft. */
static void bc_fill(void){
    if(!bc.more||bc.count>=4||!bc.count||ui.play!=PLAY_BOARD||ui.overlay||ui.locked)return;
    uint8_t query[BC_SIZE]={BC_READ,bc.board,2};
    bc_set_id(query,bc_id(bc.posts[bc.count-1]));
    if(bc_send(bc.nest,query)){bc.probe=BC_READ;bc.probe_room=bc.board;bc.history=1;}
}
static void bc_append(const uint8_t *data,bool older){
    bool modern=(data[2]&128)!=0;
    bool prepend=!older&&modern&&(data[2]&2)&&bc.count;
    bool overflow=prepend&&bc.count==4;
    if(!older){
        if(prepend){
            if(bc.count==4)bc.count--;
            memmove(bc.posts[1],bc.posts[0],bc.count*BC_SIZE);
        }else bc.count=0;
    }
    if(bc_id(data)&&bc.count<4){
        uint8_t *p=bc.posts[older?bc.count:0];
        memcpy(p,data,BC_SIZE);bc.count++;
    }
    bc.more=prepend?(bc.more||overflow):(bc_id(data)&&(!modern||(data[2]&4)));
    bc_fill();
}
void px_ui_city_reply(const uint8_t *data){
    int op=bc.pending;
    bool history=bc.history,background=bc.probe!=0&&!op;
    bc.history=0;
    if(bc.probe){
        int probe=bc.probe;
        bool watching=bc.watching;
        bc.probe=0;bc.watching=false;
        if(watching&&data[0]==2)bc.legacy=true;
        if(op&&(data[0]==1||data[0]==4||data[0]==8)){
            memset(bc.deferred,0,sizeof bc.deferred);
            bc.pending=0;bc_clear();bc.note="Big City access changed.";bc_redraw();return;
        }
        if(op){
            bool sent=bc_send(bc.nest,bc.deferred);
            memset(bc.deferred,0,sizeof bc.deferred);
            if(!sent){uint8_t error[BC_SIZE]={7};px_ui_city_reply(error);}
            return;
        }
        if(watching&&bc.legacy)return;
        if(ui.play!=PLAY_BOARD||ui.locked||ui.overlay||bc.board!=bc.probe_room||
           (probe==BC_READ?(bc.page!=BC_FEED&&bc.page!=BC_WRITE):bc.page!=BC_GAMES))return;
        if(!data[0]&&data[1]==probe){
            bc.slow=false;
            if(probe==BC_READ){
                if(!history&&bc_id(data)==(bc.count?bc_id(bc.posts[0]):0)&&
                   (!bc.count||!(data[2]&128)||(data[2]&8)))return;
            }else if(!memcmp(data+2,bc.game+2,BC_SIZE-2))return;
        }
        op=probe;
    }
    if(!op)return;
    bc.pending=0;bc.last=lv_tick_get();
    if(data[0]||data[1]!=op){
        if(op==BC_MOVE)memcpy(&city_match.four,bc.game+20,sizeof city_match.four);
        if(op==BC_PUBLISH&&!board_draft[0])memcpy(board_draft,bc.sending,sizeof board_draft);
        if(background&&(data[0]==5||data[0]==7||data[0]==9)){
            bc.slow=true;return;
        }
        if(op==BC_QUIT){bc_clear();bc.note="Left locally. Could not confirm online.";bc_redraw();return;}
        static const char *const errors[]={"Try again.","Big City is closed for now.","This action is unavailable.",
          "Posting paused or restricted.","Opt in again to continue.","Slow mode. Wait a moment.",
          "That game has changed.","Nest timed out. Refresh to check.","Allow Big City in My Flock and on the Nest.","Nest needs a Flock connection.",
          "FALCON declined that name. Try an alias.","Name check unavailable. Try an alias."};
        if(data[0]==1||data[0]==4||data[0]==8){bc_clear();}
        if(data[0]==6&&op==BC_MOVE){
            bc_request(BC_LOBBY,bc_id(bc.game),1);return;
        }
        if(data[0]==6)memset(bc.game,0,sizeof bc.game);
        bc.note=errors[data[0]<12?data[0]:0];
        bc_redraw();return;
    }
    bc.mask=data[3]&7;
    if(op==BC_OPT_IN||op==BC_SYNC){
        bc.shared=data[3]&0xc0;bc.page=BC_HOME;bc.consent=true;memcpy(bc.alias,data+8,12);bc.alias[12]=0;
    }else if(op==BC_QUIT){
        bc_clear();bc.note="You left Big City.";
    }else if(op==BC_JOIN||op==BC_HIDE){
        bc.count=0;bc.page=BC_FEED;
        if(ui.play==PLAY_BOARD&&!ui.locked&&!ui.overlay){bc_request(BC_READ,0,0);return;}
    }else if(op==BC_READ){
        if(!history&&bc.cursor&&!background)bc.count=0;
        if(history||bc_id(data)||!bc.older)bc_append(data,history);
        else bc.note="No older messages.";
        if(background&&!history)bc.note=NULL;
    }else if(op==BC_PUBLISH){
        memset(bc.sending,0,sizeof bc.sending);
        if(data[2]==1)bc.note="FALCON held your message for review.";
        else if(data[2]&128){
            bc.older=false;bc_append(data,false);
        }else if(ui.play==PLAY_BOARD&&!ui.overlay&&!ui.locked){bc.count=0;bc_request(BC_READ,0,0);return;}
    }else if(op==BC_REPORT){
        bc.page=BC_FEED;bc.note="Sent to FALCON for review.";
    }else if(op==BC_LEAVE){
        bc.count=0;bc.page=BC_HOME;memset(board_draft,0,sizeof board_draft);
    }else if(op>=BC_LOBBY&&op<=BC_CANCEL){
        bool same_move=op==BC_MOVE&&data[2]==3&&!memcmp(&city_match.four,data+20,sizeof city_match.four);
        memcpy(bc.game,data,BC_SIZE);
        if(bc.game[2]>4||(bc.game[2]&&(!px_game_known(bc.game[76])||bc.game[77]>1)))memset(bc.game,0,sizeof bc.game);
        if(bc.game[2]>=3){
            bool changed=city_match.session!=bc_id(data)||city_match.four.moves!=data[65];
            city_match.session=bc_id(data);city_match.kind=data[76];city_match.seat=data[77];
            city_match.room=-1;city_match.acked=true;city_match.state=data[2]==4?PX_PLAY_OVER:PX_PLAY_ON;
            snprintf(city_match.other,sizeof city_match.other,"%.12s",(char*)bc.game+8);
            memcpy(&city_match.four,data+20,sizeof city_match.four);
            if(changed){ui.selected=ui.promote_to=-1;city_match.fresh=true;}
            if(same_move&&ui.seen_moves==data[65]){
                city_match.fresh=false;bc_signal();return;
            }
        }
    }
    bc_redraw();
}
static void bc_launch(lv_event_t *e){
    (void)e;
    if(bc.pending)return;
    if(!bc.consent)bc.use_name=bc.use_look=false;
    bc.page=BC_HOME;bc.from=PX_TAB_PLAY;bc.note=NULL;
    ui.play=PLAY_BOARD;go_play();
}
static void bc_visit(int room){
    if(bc.board!=room)memset(board_draft,0,sizeof board_draft);
    if(bc.board!=room||bc.older)bc.count=0;
    bc.board=room;bc.page=BC_FEED;bc.older=false;
    if(bc.mask&(1<<room))bc_request(BC_READ,0,0);
    else bc_request(BC_JOIN,0,0);
}
static void bc_from_chat(lv_event_t *e){
    if(bc.pending)return;
    ui.play=PLAY_BOARD;bc.from=PX_TAB_CHATS;
    bc_visit((int)(intptr_t)lv_event_get_user_data(e));
}
static void bc_chat_rows(lv_obj_t *list){
    if(!bc.consent||!bc.mask)return;
    heading(list,"Big City / Public");
    lv_obj_t *g=card(list);
    for(int i=0;i<3;i++)if(bc.mask&(1<<i)){
        lv_obj_t *left;
        row(g,&left,squares[i],"Public chat",bc_from_chat,(void*)(intptr_t)i);
        lv_obj_center(launcher_icon(left,ICON_CITY));
    }
}
static void bc_back(lv_event_t *e){
    (void)e;
    if(bc.pending||bc.page==BC_HOME||(bc.from==PX_TAB_CHATS&&bc.page==BC_FEED)){
        go_home(bc.from);return;
    }
    bc.note=NULL;
    /* Collapsing the keyboard keeps a room's unsent draft. */
    bc.page=(bc.page==BC_WRITE||bc.page==BC_REASONS||bc.page==BC_CONFIRM)?BC_FEED:BC_HOME;
    bc_redraw();
}
static void bc_act(lv_event_t *e){
    int cmd=(int)(intptr_t)lv_event_get_user_data(e);
    if(bc.pending)return;
    bc.note=NULL;
    if(cmd>=BA_OFFER){bc_request(BC_OFFER,0,cmd-BA_OFFER);return;}
    if(cmd>=BA_FLAG){bc_request(BC_REPORT,bc_id(bc.posts[bc.selected]),cmd-BA_FLAG);return;}
    if(cmd>=BA_REASON){bc.selected=cmd-BA_REASON;bc.page=BC_REASONS;}
    else if(cmd>=BA_ROOM){bc_visit(cmd-BA_ROOM);return;}
    else switch(cmd){
    case BA_PROFILE:
        if(bc.consent){bc.use_name=(bc.shared&128)!=0;bc.use_look=(bc.shared&64)!=0;}
        bc.page=BC_PROFILE;break;
    case BA_NAME:bc.use_name=!bc.use_name;break;
    case BA_LOOK:bc.use_look=!bc.use_look;break;
    case BA_SAVE:if(!bc.consent){bc.page=BC_HOME;break;}
    case BA_ENROL:bc_request(BC_OPT_IN,0,1);return;
    case BA_CHANGE:bc.nest=bc_nest(bc.nest+1)?bc.nest+1:0;bc_clear();break;
    case BA_OPTOUT:bc.page=BC_EXIT;break;
    case BA_EXIT:bc_request(BC_QUIT,0,0);return;
    case BA_ALLOW:bc_request(BC_LEAVE,0,0);return;
    case BA_GAMES:bc.page=BC_GAMES;ui.seen_moves=-1;memset(bc.game,0,sizeof bc.game);bc_request(BC_LOBBY,0,0);return;
    case BA_AGAIN:bc_request(BC_LOBBY,bc.game[2]==3?bc_id(bc.game):0,bc.game[2]==3);return;
    case BA_POST:bc.page=BC_WRITE;ui.key_shift=false;ui.key_layer=0;ui.syllable[0]=0;break;
    case BA_PUBLISH:
        if(board_draft[0])bc_request(BC_PUBLISH,0,0);
        return;
    case BA_PREV:{bc.older=true;uint32_t id=bc_id(bc.posts[bc.count-1]);bc_request(BC_READ,id,0);return;}
    case BA_RELOAD:if(bc.older)bc.count=0;bc_request(BC_READ,0,0);return;
    case BA_REPORT:bc.page=BC_CONFIRM;break;
    case BA_BLOCK:bc_request(BC_HIDE,bc_id(bc.posts[bc.selected]),0);return;
    case BA_NEXT:bc_request(BC_LOBBY,bc.game[2]==1?bc_id(bc.game):UINT32_MAX,0);return;

    case BA_TAKE:bc_request(BC_ACCEPT,bc_id(bc.game),0);return;
    case BA_STOP:bc_request(BC_CANCEL,bc_id(bc.game),0);return;
    default:bc_back(NULL);return;
    }
    bc_redraw();
}
static lv_obj_t *bc_label(lv_obj_t *list,const char *text,bool bold){
    lv_obj_t *o=label(list,text);
    lv_obj_set_width(o,ui.W-U(28));
    if(bold)strong(o);
    return o;
}
static void bc_button(lv_obj_t *list,const char *text,int cmd,bool main){
    button(list,-1,text,ui.W-U(24),U(36),main?BTN_MAIN:BTN_OUTLINE,bc_act,(void*)(intptr_t)cmd);
}
static void bc_pair(lv_obj_t *list,const char *a,int k,const char *b,int l){
    lv_obj_t *line=plain(list);lv_obj_set_size(line,ui.W,U(36));center_row(line,U(5));
    button(line,-1,a,(ui.W-U(29))/2,U(36),BTN_MAIN,bc_act,(void*)(intptr_t)k);
    button(line,-1,b,(ui.W-U(29))/2,U(36),BTN_OUTLINE,bc_act,(void*)(intptr_t)l);
}
_Static_assert(sizeof(px_board_t)==56,"Board wire layout");
static void bc_move(int move){
    if(bc.page!=BC_GAMES||bc.pending||bc.game[2]!=3||!px_game_my_turn(&city_match))return;
    px_board_t next=city_match.four;
    if(!px_board_play(&next,city_match.kind,city_match.seat,move))return;
    city_match.four=next; /* provisional, reconcile against the signed-in service */
    bc_request(BC_MOVE,bc_id(bc.game),move);
}
static void bc_controls(lv_obj_t *side,bool over){
    if(bc.note)lv_label_set_text(lv_obj_get_child(side,0),bc.note);
    if(over)button(side,-1,"Find another",U(104),U(26),BTN_MAIN,bc_act,(void*)BA_NEXT);
    else{
        lv_obj_t *line=plain(side);lv_obj_set_size(line,lv_pct(100),U(27));center_row(line,U(3));
        if(bc.note)button(line,-1,"Retry",U(64),U(26),BTN_MAIN,bc_act,(void*)BA_AGAIN);
        button(line,-1,"End",U(49),U(26),BTN_OUTLINE,bc_act,(void*)BA_STOP);
    }
}
static void bc_hero(lv_obj_t *list,int pic,const char *title,const char *sub){
    lv_obj_t *band=plain(list);lv_obj_set_size(band,ui.W-U(24),U(46));
    lv_obj_t *image=pic<0?launcher_icon(band,-pic):art(band,pic,0,px_s);
    lv_obj_align(image,LV_ALIGN_LEFT_MID,U(3),0);
    lv_obj_t *t=label(band,title);strong(t);
    lv_obj_set_width(t,ui.W-U(68));lv_label_set_long_mode(t,LV_LABEL_LONG_MODE_DOTS);
    lv_obj_align(t,LV_ALIGN_LEFT_MID,U(43),-U(8));
    lv_obj_t *description=label(band,sub);
    lv_obj_set_width(description,ui.W-U(68));lv_label_set_long_mode(description,LV_LABEL_LONG_MODE_DOTS);
    lv_obj_align(description,LV_ALIGN_LEFT_MID,U(43),U(8));
    lv_obj_t *rule=plain(list);lv_obj_set_size(rule,ui.W-U(24),px_s);
    lv_obj_add_event_cb(rule,dots,LV_EVENT_DRAW_MAIN,(void*)1);
}
static void bc_game_view(lv_obj_t *list){
    uint8_t *game=bc.game;
    char info[64];
    if(game[2]==2){
        bc_hero(list,game_picture(game[76]),px_game_title(game[76]),"Request listed");
        lv_obj_t *wait=art(list,PIXEON_PLAY_WAITING,0,2*px_s);
        lv_obj_center(wait);
        bc_label(list,"Waiting for a player. Your request expires after five minutes.",false);
        bc_pair(list,"Refresh",BA_AGAIN,"Cancel",BA_STOP);return;
    }
    if(game[2]==1){
        snprintf(info,sizeof info,"Offered by %.12s",(const char*)game+8);
        bc_hero(list,game_picture(game[76]),px_game_title(game[76]),info);
        bc_pair(list,"Accept",BA_TAKE,"Next",BA_NEXT);
    }else bc_hero(list,PIXEON_PLAY_WAITING,"No open requests","Try again or offer a game");
    bc_label(list,"Offer a game",true);
    bc_label(list,"Your public name is listed for 5 minutes. Game moves only. No private chat.",false);
    for(unsigned i=0;i<sizeof games/sizeof games[0];i+=2){
        lv_obj_t *line=plain(list);lv_obj_set_size(line,ui.W,U(37));center_row(line,U(3));
        for(unsigned j=i;j<i+2&&j<sizeof games/sizeof games[0];j++){
            int kind=games[j];
            lv_obj_t *tile=game_choice(line,game_picture(kind),px_game_title(kind),BTN_OUTLINE);
            lv_obj_add_event_cb(tile,bc_act,LV_EVENT_CLICKED,(void*)(intptr_t)(BA_OFFER+kind));
        }
        if(i+1==sizeof games/sizeof games[0])
            button(line,PIXEON_ICON_UNDO,"Refresh",ui.W/2-U(6),U(35),BTN_MAIN,bc_act,(void*)BA_AGAIN);
    }
}
static void bc_text_changed(void){
    if(!ui.field_label)return;
    const char *shown=board_draft;
    int w=lv_obj_get_width(ui.field_label);
    while(*shown&&w>0&&text_w(shown)>w)do shown++;while(((unsigned char)*shown&0xc0)==0x80);
    lv_label_set_text(ui.field_label,*shown?shown:px_tr(S_TYPE_HERE));
    lv_obj_set_style_text_color(ui.field_label,*shown?PX_BLACK:PX_DARK,0);
}
static void bc_chat(int bh,int keyboard){
    int compose=U(40)+keyboard;
    lv_obj_t *log=scroll_list(ui.body,0,bh-compose);lv_obj_update_layout(log);
    lv_obj_set_style_pad_top(log,U(6),0);
    lv_obj_t *info=plain(log);lv_obj_set_size(info,ui.W,U(28));center_row(info,U(3));
    icon(info,PIXEON_ICON_PUBLIC_ROOM);strong(label(info,"Public"));
    if(bc.count==4&&bc.more)button(info,-1,"Older",U(50),U(26),BTN_FLAT,bc_act,(void*)BA_PREV);
    if(bc.older||bc.note)button(info,-1,"Latest",U(58),U(26),BTN_FLAT,bc_act,(void*)BA_RELOAD);
    button(info,-1,"Leave",U(44),U(26),BTN_FLAT,bc_act,(void*)BA_ALLOW);
    if(!bc.count&&bc.pending!=BC_PUBLISH){
        lv_obj_t *empty=plain(log);lv_obj_set_size(empty,ui.W,U(78));center_row(empty,U(7));
        art(empty,PIXEON_SCANNING,0,px_s);label(empty,bc.pending?"Opening chat…":"No messages here yet");
    }
    // add_message copies the text and portrait. Public rooms carry text only.
    px_card_t *card=calloc(1,sizeof *card);
    for(int i=(int)bc.count-1;i>=0&&card;i--){
        const uint8_t *p=bc.posts[i];
        px_msg_t msg={.card=card,.own=(p[2]&1)!=0};
        memcpy(msg.name,p+8,12);
        char text[BC_TEXT+1]={0};memcpy(text,p+20,BC_TEXT);
        px_card_set_text(card,text);
        card->styled=true;
        if(p[119]&128){
            static const int shift[]={0,4,11,16,21,26},mask[]={15,127,31,31,31,15};
            uint32_t look=bc_id(p+112);
            for(int k=0;k<6;k++)card->outfit[k]=(look>>shift[k])&mask[k];
        }else card->outfit[1]=1+p[119]%12;
        lv_obj_t *author=add_message(log,&msg,NULL,NULL,-1);
        if(author){
            lv_obj_t *wrap=lv_obj_get_parent(author);
            lv_obj_set_clickable(wrap,true);
            lv_obj_add_event_cb(wrap,bc_act,LV_EVENT_CLICKED,(void*)(intptr_t)(BA_REASON+i));
            lv_obj_t *more=label(author," ···");
            lv_obj_set_style_text_color(more,PX_DARK,0);
        }
    }
    if(card&&bc.pending==BC_PUBLISH){
        px_msg_t queued={.card=card,.own=true,.status=PX_MSG_QUEUED};
        px_card_set_text(card,bc.sending);
        add_message(log,&queued,NULL,NULL,-1);
    }
    free(card);
    if(bc.note){
        lv_obj_t *notice=plain(log);lv_obj_set_size(notice,ui.W,U(39));center_row(notice,U(6));
        launcher_icon(notice,ICON_FALCON);
        lv_obj_t *t=label(notice,bc.note);lv_obj_set_width(t,ui.W-U(54));
    }
    lv_obj_update_layout(log);lv_obj_scroll_to_y(log,LV_COORD_MAX,LV_ANIM_OFF);
    lv_obj_t *comp=box(ui.body,K_BAR,NULL);
    lv_obj_set_pos(comp,0,bh-compose);lv_obj_set_size(comp,ui.W,compose);
    lv_obj_t *line=plain(comp);lv_obj_set_size(line,ui.W,U(40));center_row(line,U(3));
    box_t *fb;
    lv_obj_t *field=box(line,K_FIELD,&fb);lv_obj_set_size(field,ui.W-U(44),U(29));
    fb->thin=true;fb->checked=keyboard!=0;fb->action="Type here";
    lv_obj_set_clickable(field,true);
    lv_obj_add_event_cb(field,bc_act,LV_EVENT_CLICKED,(void*)(intptr_t)(keyboard?BA_BACK:BA_POST));
    ui.field_label=label(field,"");lv_obj_align(ui.field_label,LV_ALIGN_LEFT_MID,U(5),0);
    lv_obj_set_width(ui.field_label,ui.W-U(54));lv_obj_set_height(ui.field_label,LH+2*EP);
    lv_label_set_long_mode(ui.field_label,LV_LABEL_LONG_MODE_CLIP);
    lv_obj_t *send=button(line,PIXEON_ICON_SEND,NULL,U(30),U(29),BTN_MAIN,bc_act,(void*)BA_PUBLISH);
    ((box_t*)lv_obj_get_user_data(send))->action="Send";
    lv_obj_update_layout(line);bc_text_changed();
    if(keyboard)build_keys(comp,U(40),keyboard-U(2));
}
static void bc_show(void){
    if(ui.overlay||ui.locked||ui.play!=PLAY_BOARD)return;
    static lv_timer_t *timer;
    if(!timer)timer=lv_timer_create(bc_tick,125,NULL);
    ui.room=-1;ui.join=false;ui.pad_img=ui.tune_strip=ui.ink_left=NULL;
    ui.pad_text=ui.field_label=NULL;
    if(bc.page==BC_GAMES&&bc.game[2]>=3){
        draw_match(&city_match,true,ui.game_session==city_match.session&&ui.seen_moves>=0);bc_signal();return;
    }
    topbar(bc.page==BC_HOME?"Big City":bc.page==BC_GAMES?"Game requests":
           (bc.page==BC_FEED||bc.page==BC_WRITE)?squares[bc.board]:"Big City",(bc.page==BC_FEED||bc.page==BC_WRITE)?PIXEON_ICON_PUBLIC_ROOM:-1,bc_back,NULL);
    lv_obj_clean(ui.body);
    int bh=lv_obj_get_height(ui.body);
    bc_signal();
    int keyboard=bc.page==BC_WRITE?U(4*28+3+(composing_han()?26:0)):0;
    if(bc.page==BC_FEED||bc.page==BC_WRITE){bc_chat(bh,keyboard);return;}
    lv_obj_t *list=scroll_list(ui.body,0,bh-keyboard);
    lv_obj_set_flex_align(list,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(list,U(6),0);
    lv_obj_set_style_pad_ver(list,U(7),0);
    char line[100];
    if(bc.note){
        if(strstr(bc.note,"FALCON"))launcher_icon(list,ICON_FALCON);
        bc_label(list,bc.note,true);
    }
    if(bc.page==BC_PROFILE){
        bc_hero(list,-ICON_CITY,"Public profile","Optional · shown to everyone");
        bc_label(list,"Show your name in chats and games, or use an alias. Your outfit appears on new posts only.",false);
        snprintf(line,sizeof line,"%s  Use name: %.12s",bc.use_name?"[x]":"[ ]",px_model()->name);
        bc_button(list,line,BA_NAME,false);
        bc_button(list,bc.use_look?"[x]  Share my outfit":"[ ]  Share my outfit",BA_LOOK,false);
        bc_label(list,"FALCON checks names before entry. Changes apply to future posts.",false);
        bc_button(list,bc.consent?"Save profile":"Use these choices",BA_SAVE,true);
    }else if(bc.page==BC_HOME){
        const char *name=bc_nest?bc_nest(bc.nest):NULL;
        if(!name){
            bc_hero(list,-ICON_CITY,"Big City","Public chats");
            bc_label(list,"Register with a Nest first. Its owner can allow this Birb in My Flock and on the Nest.",false);
            button(list,-1,px_tr(S_NESTS_NEAR),ui.W-U(24),U(42),BTN_MAIN,nests_shortcut,NULL);
            return;
        }
        snprintf(line,sizeof line,"Via %s%s%.12s",name,bc.consent?" / ":"",bc.alias);
        bc_hero(list,-ICON_CITY,bc.consent?"Public chats":"Welcome to Big City",line);
        if(!bc.consent){
            bc_label(list,"These chats are public. Strangers can read and reply. You may see upsetting posts.",false);
            bc_hero(list,-ICON_FALCON,"FALCON monitors","Every public post");
            bc_label(list,"Keep personal details private. Staff review reports. Posts last 24 hours and reports last 30 days.",false);
            snprintf(line,sizeof line,"Public profile / %s%s",bc.use_name?px_model()->name:"Alias",bc.use_look?" + outfit":"");
            bc_button(list,line,BA_PROFILE,false);
            bc_button(list,"I agree / Enter Big City",BA_ENROL,true);
            if(bc_nest(1))bc_button(list,"Change Nest",BA_CHANGE,false);
            bc_button(list,"Not now",BA_BACK,false);
        }else{
            for(int i=0;i<3;i++){
                snprintf(line,sizeof line,"%s  /  %s",bc.mask&(1<<i)?"Open":"Join",squares[i]);
                int pics[]={PIXEON_ICON_PUBLIC_ROOM,PIXEON_ICON_DRAW_TOGGLE,PIXEON_ICON_PLAY};
                lv_obj_t *choice=button(list,pics[i],NULL,ui.W-U(24),U(48),BTN_OUTLINE,bc_act,(void*)(intptr_t)(BA_ROOM+i));
                lv_obj_t *txt=plain(choice);lv_obj_set_size(txt,ui.W-U(75),U(33));
                strong(label(txt,line));lv_obj_align(label(txt,topics[i]),LV_ALIGN_BOTTOM_LEFT,0,0);
                icon(choice,PIXEON_ICON_NEXT_ROOM);
            }
            bc_button(list,"Find a game",BA_GAMES,true);
            bc_button(list,"Public profile",BA_PROFILE,false);
            bc_button(list,"Leave Big City",BA_OPTOUT,false);
        }
    }else if(bc.page==BC_EXIT){
        bc_label(list,"Leave all public chats and cancel any game? Published posts expire after 24 hours.",false);
        bc_button(list,"Leave Big City",BA_EXIT,true);
        bc_button(list,"Keep my place",BA_BACK,false);
    }else if(bc.page==BC_GAMES)bc_game_view(list);
    else if(bc.page==BC_REASONS){
        bc_label(list,"Public message",true);
        bc_label(list,(char*)bc.posts[bc.selected]+20,false);
        bc_button(list,"Report to FALCON",BA_REPORT,true);
        bc_button(list,"Hide this Birb",BA_BLOCK,false);
    }else if(bc.page==BC_CONFIRM){
        bc_hero(list,-ICON_FALCON,"Report to FALCON","What happened?");
        const char *names[]={"Spam","Harassment","Personal details","Something else"};
        for(int i=0;i<4;i++)bc_button(list,names[i],BA_FLAG+i,false);
    }
}
