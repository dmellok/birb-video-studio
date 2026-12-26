/* Closed test transport. Default builds have no submit callback. Demo and
 * pilot books occupy separate storage keys. All state changes are on the UI thread. */
enum { PB_IDLE, PB_JOIN, PB_CHECK, PB_SEND, PB_PASS, PB_SKIP, PB_KEEP, PB_LEAVE };
static px_post_submit_t pb_send;
static int pb_busy;
static const char *pb_note;
void px_ui_post_transport(px_post_submit_t send)
{
    if(!post.loaded)pb_send=send;
}
static void pb_submit(int op)
{
    static const char *const actions[]={"","join","check","send","pass","skip","keep","leave"};
    if(!pb_send || pb_busy)return;
    char body[180]="{}";
    if(op==PB_JOIN)strcpy(body,"{\"consent\":true}");
    if(op==PB_SEND){
        uint8_t wire[BP_BYTES];
        size_t n=bp_encode(&book.draft,wire);
        if(n!=15)return;
        int used=snprintf(body,sizeof body,"{\"card\":[");
        for(size_t j=0;j<n;j++)used+=snprintf(body+used,sizeof body-used,"%s%u",j?",":"",wire[j]);
        strcpy(body+used,"]}");
    }
    if(op==PB_KEEP)snprintf(body,sizeof body,"{\"receipt\":%lu}",(unsigned long)book.receipt);
    if(op==PB_PASS)snprintf(body,sizeof body,"{\"ticket\":\"%.36s\",\"stamp\":[%u,%u,%u]}",
        book.ticket,post.add.place,post.add.phrase,post.add.reaction);
    if(op==PB_SKIP)snprintf(body,sizeof body,"{\"ticket\":\"%.36s\"}",book.ticket);
    if(pb_send(actions[op],body)){pb_busy=op;pb_note="Checking post...";}
    else pb_note="Check Wi-Fi settings";
    if(ui.play==PLAY_FIELD && fd.app==4 && !ui.locked && !ui.overlay)fld_refresh();
}
static void pb_refresh(void)
{
    if(ui.play==PLAY_FIELD && fd.app==4 && !ui.locked && !ui.overlay)bp_root(B_DESK);
}
void px_ui_post_reply(int status,const uint8_t *data,size_t n)
{
    int op=pb_busy;
    if(!op)return;
    pb_busy=0;
    if(status!=200||!data||!n){
        pb_note=status==429?"Daily limit reached":status==403?"Check pilot access":
            status==409?"Mail changed. Check again.":"Could not reach post office";
        if(status==409 && (op==PB_PASS||op==PB_SKIP)){book.incoming=0;bp_save();}
        if(status==409 && op==PB_KEEP){book.receipt=0;bp_save();}
        pb_refresh();
        return;
    }
    if(op!=PB_CHECK && (n!=1||data[0])){pb_note="Invalid acknowledgement";pb_refresh();return;}
    pb_note="Post office up to date";
    if(op==PB_JOIN)book.joined=1;
    if(op==PB_LEAVE){book.joined=book.active=book.incoming=0;book.receipt=0;memset(book.ticket,0,sizeof book.ticket);}
    if(op==PB_SEND && !book.active){bp_launch(&book);pb_note="On the wing!";}
    if(op==PB_PASS)bp_pass(&book,post.add);
    if(op==PB_SKIP)book.incoming=0;
    if(op==PB_KEEP){book.receipt=0;pb_note="Welcome home!";}
    if(op==PB_CHECK){
        bp_card_t c;
        if(n==1 && !data[0])pb_note="No new mail";
        else if(n>=52 && data[0]==1 && bp_decode(&c,data+37,n-37) && c.count<BP_HOPS){
            for(int i=1;i<=36;i++)if(!strchr("0123456789abcdef-",data[i])||!data[i]){
                pb_note="Invalid ticket";pb_refresh();return;
            }
            book.incoming=0;
            bp_visit(&book,&c);
            memcpy(book.ticket,data+1,36);book.ticket[36]=0;
            pb_note="A postcard arrived!";
        }else if(n>=20 && data[0]==2 && bp_decode(&c,data+5,n-5) && bp_return(&book,&c)){
            book.receipt=((uint32_t)data[1]<<24)|((uint32_t)data[2]<<16)|((uint32_t)data[3]<<8)|data[4];
            bp_save();
            if(!post.failed)pb_submit(PB_KEEP);
            pb_refresh();return;
        }else if(n>=20 && data[0]==2 && bp_decode(&c,data+5,n-5)){
            /* A card of ours came home that this birb no longer knows (its saves were lost, say). Take it off
             * the server all the same, or every later check would stop here and no mail could ever arrive. */
            book.receipt=((uint32_t)data[1]<<24)|((uint32_t)data[2]<<16)|((uint32_t)data[3]<<8)|data[4];
            book.active=0;
            bp_save();
            if(!post.failed)pb_submit(PB_KEEP);
            pb_refresh();return;
        }else pb_note="Unexpected postcard";
    }
    bp_save();
    pb_refresh();
}
