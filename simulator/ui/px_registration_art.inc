/* Three speckled eggs nestled in a loose weave of sticks. */
static void nest_portrait(lv_event_t *e)
{
    static const char *const rows[]={
        "             ###",
        "            #..l#",
        "       ### #...ll#",
        "      #..l##.g.ll#  ##",
        "     #...ll#....ll##.l#",
        "     #..g.l#..g.ll#...l#",
        " #  #.....ll#..ll#..g.l#",
        "  ## #.g..ll#.lll#....l#  ##",
        "#   ###..lll#####l#..l####",
        " ###ggg#######gggg####ggg###",
        "   ####llllllg####ggll###",
        " ##gggg#######llll####ggg##",
        "   ###llllllgg####ggg###",
        "    ##g#####lllg######",
        "  ##  ##gggg####gg##  ##",
        "     #  ####gggg####",
        "          ######   ##"
    };
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target(e),&a);
    lv_layer_t *l=lv_event_get_layer(e);
    int x=a.x1+(lv_area_get_width(&a)-U(28))/2, y=a.y1+(lv_area_get_height(&a)-U(17))/2;
    for(int j=0;j<17;j++) for(int i=0;rows[j][i];i++){
        char c=rows[j][i];
        if(c==' ') continue;
        lv_color_t ink=c=='#'?PX_BLACK:c=='g'?PX_DARK:c=='l'?PX_LIGHT:PX_WHITE;
        px_fill(l,x+U(i),y+U(j),x+U(i+1)-1,y+U(j+1)-1,ink);
    }
}

/* Six fixed-width block letters, with a wider break between triples. */
static void draw_pin(lv_event_t *e)
{
    static const char alphabet[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static const uint8_t glyph[][7]={
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
        {6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
        {14,17,17,15,1,2,12},{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
        {15,16,16,16,16,16,15},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},
        {31,16,16,30,16,16,16},{15,16,16,23,17,17,15},{17,17,17,31,17,17,17},
        {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},
        {16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,25,21,19,19,17},
        {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},
        {30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
        {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},
        {17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
    };
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target(e),&a);
    lv_layer_t *l=lv_event_get_layer(e);
    const char *s=lv_event_get_user_data(e);
    int w=lv_area_get_width(&a), step=LV_MIN(U(4),(w-U(6))/45);
    int x=a.x1+(w-step*43-step/2)/2,y=a.y1+(lv_area_get_height(&a)-7*step)/2;
    for(int n=0;n<6;n++) {
        const char *p=s[n]?strchr(alphabet,s[n]):NULL;
        int start=x+step*(n*7+(n>=3?3:0));
        if(!p) px_fill(l,start,y+6*step,start+5*step-1,y+7*step-1,PX_DARK);
        else for(int j=0;j<7;j++) for(int i=0;i<5;i++)
            if(glyph[p-alphabet][j] & (16>>i))
                px_fill(l,start+i*step,y+j*step,start+(i+1)*step+step/2-1,y+(j+1)*step-1,PX_BLACK);
    }
}

static void pin_display(lv_obj_t *parent,char *text)
{
    lv_obj_t *o=plain(parent);
    lv_obj_set_size(o,lv_pct(100),U(39));
    lv_obj_add_event_cb(o,draw_pin,LV_EVENT_DRAW_MAIN,text);
}
