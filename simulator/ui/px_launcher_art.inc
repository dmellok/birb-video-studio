/* Original four-tone UI sprites. Use the same 16-pixel grid as Chats and
 * People in the dock, and the larger grid for launcher and settings rows. */
enum { ICON_BOOK, ICON_HIDDEN, ICON_BOOK_SMALL, ICON_APPS, ICON_MENU, ICON_DEVICE, ICON_CITY, ICON_FALCON };
static int launcher_side(int kind)
{
    if(kind==ICON_FALCON)return 32;
    return kind==ICON_BOOK_SMALL || kind==ICON_APPS || kind==ICON_MENU ? 16:28;
}
static int launcher_scale(int kind)
{
    return kind==ICON_APPS || kind==ICON_MENU ? handheld_chrome().icon_scale : px_s;
}
static void app_symbol(lv_event_t *e)
{
    static const char *const guide[]={
        "    ######################",
        "   #llll#................#",
        "  #ggggg#................#",
        "  #glg#g#..############..#",
        "  #glg#g#................#",
        "  #glg#g#................#",
        "  #glg#g#......###.......#",
        "  #glg#g#.....#ggg#......#",
        "  #glg#g#...########..##.#",
        "  #glg#g#..#....#lll##g#.#",
        "  #glg#g#.#..#..#gggggg#.#",
        "  #glg#g#.#....#llll##g#.#",
        "  #glg#g#..#########..##.#",
        "  #glg#g#......##........#",
        "  #glg#g#................#",
        "  #glg#g#...##########...#",
        "  #glg#g#................#",
        "  #glg#g#....#######.....#",
        "  #glg#g#................#",
        "  #ggggg#................#",
        "  #gg#####################",
        "  ###lllllllllllllllllll#",
        "  ##.............####...#",
        "  #.lllllllllllll#gg#lll#",
        "  ##.............#gg#...##",
        "   ###############gg######",
        "                 ####",
        "                 #  #"
    };
    static const char *const hidden[]={
        "", "", "",
        "  #########",
        " #lllllllll#",
        "#lllllllllll##############",
        "#lggggggggggggggggggggggg#",
        "#lggggggggggggggggggggggg#",
        "#l#########################",
        "##.........................#",
        "##.........................#",
        "##.........................#",
        "##.....##............##....#",
        "##......##..........##.....#",
        "##.......###......###......#",
        "##......#.##########.#.....#",
        "##.....#....######....#....#",
        "##........#...##...#.......#",
        "##.......#....##....#......#",
        "##.........................#",
        "##.........................#",
        "##.........................#",
        "##lllllllllllllllllllllllll#",
        " ##########################",
        "", "", "", ""
    };
    static const char *const small[]={
        "  #############",
        " #ll#.........#",
        " #gg#.#######.#",
        " #gg#.........#",
        " #gg#...##....#",
        " #gg#..####.###",
        " #gg#.#.#lg#g##",
        " #gg#..####.###",
        " #gg#.........#",
        " #gg#..#####..#",
        " #gg#.........#",
        " #g############",
        " ##llllll###.#",
        " #.......#g#.#",
        "  ########g####",
        "         # #"
    };
    static const char *const apps[]={
        " #####      #",
        "#.lllg#     #",
        "#llllg#    #l#",
        "#llllg#  ##.lg##",
        "#llllg#    #g#",
        "#ggggg#     #",
        " #####      #",
        "",
        "",
        " ## ##     ###",
        "#.l#ll#   #.ll#",
        "#llllg#  #.lllg#",
        "#llggg#  #llllg#",
        " #lgg#   #lllgg#",
        "  #g#     #ggg#",
        "   #       ###"
    };
    static const char *const menu[]={
        "  ############",
        " #.llllllllllg#",
        " #gggggggggggg#",
        "  ############",
        "",
        "",
        "  ############",
        " #.llllllllllg#",
        " #gggggggggggg#",
        "  ############",
        "",
        "",
        "  ############",
        " #.llllllllllg#",
        " #gggggggggggg#",
        "  ############"
    };
    static const char *const device[]={
        "    ###################",
        "   #..................g#",
        "  #.lllllllllllllllllllg#",
        "  #.l#################lg#",
        "  #.l#ggggggggggggggg#lg#",
        "  #.l#g..............#lg###",
        "  #.l#g..............#lg#g#",
        "  #.l#g..............#lg#g#",
        "  #.l#g..............#lg###",
        "  #.l#g....#####.....#lg#",
        "  #.l#g..#########...#lg#",
        "  #.l#g.##.......##..#lg#",
        "  #.l#g.....###......#lg###",
        "  #.l#g...#######....#lg#g#",
        "  #.l#g...#.....#....#lg###",
        "  #.l#g..............#lg#",
        "  #.l#g.....###......#lg#",
        "  #.l#g.....###......#lg#",
        "  #.l#g......#.......#lg#",
        "  #.l#g..............#lg#",
        "  #.l#g..............#lg#",
        "  #.l#g..............#lg#",
        "  #.l#################lg#",
        "  #.lllllllllllllllllllg#",
        "  #.lllllll#####lllllllg#",
        "  #llllllllllllllllllllg#",
        "   #ggggggggggggggggggg#",
        "    ###################"
    };
    static const char *const skyline[]={
        "             #",
        "        #    #     #",
        "    #    #   #    #",
        "     #     #####     #",
        "          #..llg#   #",
        "         #....llg#",
        "         #.##.##g#",
        "      ####.##.##g#",
        "     #llg#....llg#   ###",
        "     #llg#.##.##g#  #..g#",
        "     #ggg#.##.##g####..g#",
        "    ##llg#....llg#..#ggg#",
        "  ##g#llg#.##.##g#ll#..g#",
        " #.lg#ggg#.##.##g#ll#ggg###",
        " #.lg#llg#....llg#gg#..g#l#",
        " #ggg#############ll#ggg#l#",
        " #lg#............###g..g#g#",
        " #lg#..............#g..g#l#",
        " #gg#..##..##..##..#gggg#l#",
        " #lg#..##..##..##..#g..g#g#",
        " #lg#..............#g..g#l#",
        " #gg#..............#gggg#l#",
        " #######.....#######gggg###",
        "       #...g#",
        "       #..g#",
        "       #.g#",
        "       ###",
        ""
    };
    static const char *const falcon[]={
        "",
        "           ###########",
        "        ###ggggggggggg##",
        "      ##ggllgggggggggggg##",
        "     #ggllggggggggggggg####",
        "    #glgggggggggg###########",
        "   #glggggggg################",
        "   #gggggg####################",
        "  #ggggg######################",
        "  #gggg#########gggg##########",
        " #gggg###########...gg########",
        " #ggg############ll....l#llll##",
        " #gg#############l##.###lll#lgg#",
        " #gg#############l######lggggg##",
        " #g#######....####lllll##lllgg##",
        " #g#####.......#########ggg#####",
        " ######..l......######.#########",
        " #####..l.......######....######",
        "#####..ll.......######..llg####",
        "####..ll........######..### ###",
        "###..ll.........#####g.l#   ##",
        "##..lll...l.....g###g..#",
        "#..lll...ll......g##...#",
        " ##lll..ll........g...#",
        "   #ll................#",
        "    ##l...g#...g#....#",
        "      ##...g....g...#",
        "        ##....g#...#",
        "          ##...g..#",
        "            ##...#",
        "              ###",
        ""
    };
    static const char *const *const sprites[]={
        [ICON_BOOK]=guide, [ICON_HIDDEN]=hidden, [ICON_BOOK_SMALL]=small,
        [ICON_APPS]=apps, [ICON_MENU]=menu, [ICON_DEVICE]=device, [ICON_CITY]=skyline, [ICON_FALCON]=falcon
    };
    int kind=(intptr_t)lv_event_get_user_data(e);
    const char *const *rows=sprites[kind];
    int scale=launcher_scale(kind);
    int height=launcher_side(kind);
    lv_obj_t *o=lv_event_get_target_obj(e);
    lv_area_t a;
    lv_obj_get_coords(o,&a);
    lv_layer_t *l=lv_event_get_layer(e);
    bool inv=lv_color_brightness(lv_obj_get_style_text_color(o,0))>127;
    for(int j=0;j<height;j++) for(int x=0;rows[j][x];){
        int start=x;
        char c=rows[j][x++];
        while(rows[j][x]==c)x++;
        if(c==' ') continue;
        lv_color_t ink=c=='#'?(inv?PX_WHITE:PX_BLACK):c=='.'?(inv?PX_BLACK:PX_WHITE):
                       (c=='l')!=inv?PX_LIGHT:PX_DARK;
        px_fill(l,a.x1+scale*start,a.y1+scale*j,a.x1+scale*x-1,a.y1+scale*(j+1)-1,ink);
    }
}

static lv_obj_t *launcher_icon(lv_obj_t *parent,int kind)
{
    lv_obj_t *pic=plain(parent);
    int side=launcher_side(kind)*launcher_scale(kind);
    lv_obj_set_size(pic,side,side);
    lv_obj_add_event_cb(pic,app_symbol,LV_EVENT_DRAW_MAIN,(void*)(intptr_t)kind);
    return pic;
}
