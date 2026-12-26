#include "px_art.h"
#include "px_draw.h"
#include "px_pack.h"
#include <stdlib.h>
#include <string.h>

/*
 * Pictures are scaled once into small grey + alpha images and kept in a cache.
 * LVGL renders after the draw callbacks return, so nothing is freed while a
 * refresh is in progress: the cache is trimmed when the display reports that
 * rendering has finished.
 */
enum { MODE_TONE, MODE_INK, MODE_INK_INV };
enum { KEEP_ENTRIES = 96, KEEP_BYTES = 3 * 1024 * 1024 };

typedef struct entry {
    struct entry  *next;
    uint32_t       what;        /* art id, robot or packed wardrobe key */
    uint16_t       frame;
    uint8_t        mul, mode;
    uint32_t       used, bytes;
    lv_image_dsc_t dsc;
    uint8_t        px[];
} entry_t;

static entry_t *cache;
static uint32_t clock_;
static bool     mono;

/* The sheets, as they lie in the art pack (tools/make_pack.py). None until a pack is in use. */
static const uint8_t *art;
static size_t art_len;
typedef struct { uint16_t w, h, cw, ch; const uint8_t *px, *end; } cell_t;

void px_art_pack(const uint8_t *data, size_t len)
{
    art = len >= 4 ? data : NULL;
    art_len = len;
    for (entry_t *e = cache, *next; e; e = next) { next = e->next; free(e); }    /* drawn from another pack */
    cache = NULL;
}

static void trim_cb(lv_event_t *e)
{
    (void)e;
    for (;;) {
        uint32_t n = 0, bytes = 0;
        entry_t **oldest = NULL;
        for (entry_t **p = &cache; *p; p = &(*p)->next) {
            n++; bytes += (*p)->bytes;
            if (!oldest || (*p)->used < (*oldest)->used) oldest = p;
        }
        if (n <= KEEP_ENTRIES && bytes <= KEEP_BYTES) return;
        if (n <= 1) return;
        entry_t *gone = *oldest;
        *oldest = gone->next;
        free(gone);
    }
}

void px_art_init(lv_display_t *disp, bool is_mono)
{
    mono = is_mono;
    lv_display_add_event_cb(disp, trim_cb, LV_EVENT_REFR_READY, NULL);
}

/* Which sheet cell holds this picture, and where its packed pixels are. False without a pack. */
static bool cell(int id, int frame, cell_t *c)
{
    const pixeon_emoji_info_t *in = &pixeon_emoji[id];
    bool small = (frame & PX_ART_SMALL) && in->alternate.width && in->alternate.width < in->size.width;
    const pixeon_size_t *sz = small ? &in->alternate : &in->size;
    memset(c, 0, sizeof *c);
    if (!art || (size_t)sz->sheet >= px_rd16(art) || 4 + 16 * ((size_t)sz->sheet + 1) > art_len) return false;
    const uint8_t *s = art + 4 + 16 * sz->sheet;
    c->w = (uint16_t)px_rd16(s); c->h = (uint16_t)px_rd16(s + 2);
    c->cw = (uint16_t)px_rd16(s + 4); c->ch = (uint16_t)px_rd16(s + 6);
    if (!c->cw || !c->ch) return false;
    int cols = c->w / c->cw, col = small ? 0 : (frame & 0xFF);
    if (col >= cols) col = 0;
    size_t n = (size_t)sz->row * cols + col, table = px_rd32(s + 12);
    if (n >= px_rd32(s + 8) || table + 4 * (n + 2) > art_len) return false;
    size_t from = px_rd32(art + table + 4 * n), to = px_rd32(art + table + 4 * n + 4);
    if (from > to || to > art_len) return false;
    c->px = art + from; c->end = art + to;
    return true;
}

void px_art_size(int id, int frame, int *w, int *h)
{
    cell_t c;
    cell(id, frame, &c);
    *w = c.cw ? c.cw : 16; *h = c.ch ? c.ch : 16;
    if (!c.cw) {                                           /* no pack: the size still comes from the table */
        const pixeon_emoji_info_t *in = &pixeon_emoji[id];
        bool small = (frame & PX_ART_SMALL) && in->alternate.width && in->alternate.width < in->size.width;
        *w = small ? in->alternate.width : in->size.width;
        *h = small ? in->alternate.height : in->size.height;
    }
}

/* Lays one picture over lum/al (source size), following the pack's coverage and ink rules. */
static void compose(uint8_t *lum, uint8_t *al, int id, int frame, int mode)
{
    static const uint8_t grey[4] = { 0x00, 0x55, 0xAA, 0xFF };
    cell_t c;
    if (!cell(id, frame, &c)) return;
    int total = c.cw * c.ch, o = 0;
    for (const uint8_t *p = c.px; p < c.end && o < total;) {
        int run, v;
        if (*p < 0xE0) { run = (*p >> 5) + 1; v = *p & 31; p++; }
        else if (p + 1 < c.end) { run = (*p & 31) + 8; v = p[1] & 31; p += 2; }
        else break;
        if (run > total - o) run = total - o;
        if (frame & PX_ART_SILHOUETTE) {
            if (v & 16) memset(al + o, 0xFF, (size_t)run);
        } else if (mode == MODE_TONE) {
            if (v & 4) { memset(lum + o, grey[v & 3], (size_t)run); memset(al + o, 0xFF, (size_t)run); }
        } else if (v & 16) {
            bool dark = !!(v & 8) != (mode == MODE_INK_INV);
            memset(lum + o, dark ? 0x00 : 0xFF, (size_t)run); memset(al + o, 0xFF, (size_t)run);
        }
        o += run;
    }
}

#include "px_robots.inc"
/* Same full-body pixels as Nest Studio's chat view. Gold becomes white on e-ink. */
static void robot_portrait(uint8_t *lum,uint8_t *alpha,unsigned robot,int mode)
{
    const uint8_t *pixels=robot_pixels[robot-1];
    for(int i=0;i<38*38;i++){
        unsigned c=(pixels[i/2]>>((i&1)*4))&15;
        if(!c) continue;
        lum[i]=mode==MODE_TONE?(c==1?0:c==2?85:c==3?170:255):((c<=2)!=(mode==MODE_INK_INV)?0:255);
        alpha[i]=255;
    }
}

static void record(entry_t *e,uint32_t what,int frame,int mul,int mode,uint32_t bytes,int w,int h)
{
    e->what = what; e->frame = (uint16_t)frame; e->mul = (uint8_t)mul; e->mode = (uint8_t)mode;
    e->used = clock_; e->bytes = bytes;
    e->dsc.header.magic = LV_IMAGE_HEADER_MAGIC;
    e->dsc.header.cf = LV_COLOR_FORMAT_AL88;
    e->dsc.header.w = (uint32_t)(w * mul);
    e->dsc.header.h = (uint32_t)(h * mul);
    e->dsc.header.stride = (uint32_t)(w * mul * 2);
    e->dsc.data = e->px;
    e->dsc.data_size = bytes;
    e->next = cache;
    cache = e;
}

static entry_t *get(uint32_t what, int frame, int mul, bool inverted)
{
    int mode = inverted ? MODE_INK_INV : mono ? MODE_INK : MODE_TONE;
    clock_++;
    for (entry_t *e = cache; e; e = e->next)
        if (e->what == what && e->frame == frame && e->mul == mul && e->mode == mode) { e->used = clock_; return e; }

    int w = 16, h = 16;
    if ((what & 0x18000)==0x18000) w=h=38;
    else if (!(what & 0x10000)) px_art_size((int)what, frame, &w, &h);
    uint8_t *lum = calloc(2, (size_t)w * h), *al = lum + (size_t)w * h;
    if ((what & 0x18000) == 0x18000) {
        robot_portrait(lum, al, what & 0xff, mode);
    } else {
        compose(lum, al, (int)what, frame, mode);
    }

    uint32_t bytes = (uint32_t)(w * mul) * (uint32_t)(h * mul) * 2;
    entry_t *e = calloc(1, sizeof *e + bytes);
    for (int y = 0; y < h * mul; y++) {
        uint8_t *row = e->px + (size_t)y * w * mul * 2;
        for (int x = 0; x < w * mul; x++) {
            int o = (y / mul) * w + x / mul;
            row[2 * x] = lum[o];
            row[2 * x + 1] = al[o];
        }
    }
    free(lum);
    record(e,what,frame,mul,mode,bytes,w,h);
    return e;
}

static void put(lv_layer_t *l, const entry_t *e, int x, int y)
{
    lv_area_t a = { x, y, x + (int)e->dsc.header.w - 1, y + (int)e->dsc.header.h - 1 }, in;
    if (px_direct(l, &a, &in)) {
        for (int r = in.y1; r <= in.y2; r++) {
            const uint8_t *src = e->px + (size_t)(r - y) * e->dsc.header.stride + (size_t)(in.x1 - x) * 2;
            uint8_t *dst = px_direct_row(l, in.x1, r);
            for (int c = in.x1; c <= in.x2; c++, src += 2, dst++) {
                if (src[1] == 0xFF) *dst = src[0];
                else if (src[1]) *dst = (uint8_t)((src[0] * src[1] + *dst * (255 - src[1])) / 255);
            }
        }
        return;
    }
    lv_draw_image_dsc_t d;
    lv_draw_image_dsc_init(&d);
    d.src = &e->dsc;
    lv_draw_image(l, &d, &a);
}

void px_art_draw(lv_layer_t *l, int id, int frame, int x, int y, int mul, bool inverted)
{
    if (id < 0 || id >= PIXEON_ASSET_COUNT) return;
    put(l, get((uint32_t)id, frame, mul, inverted), x, y);
}

void px_art_robot_draw(lv_layer_t *l, unsigned robot, int x, int y, int mul, bool inverted)
{
    if (robot >= 1 && robot <= 10) put(l, get(0x18000u | robot, 0, mul, inverted), x, y);
}

int px_art_from_codepoint(uint32_t cp)
{
    int i = pixeon_text_index(cp);
    return i >= 0 && pixeon_emoji[i].codepoint == cp ? i : -1;
}

const lv_image_dsc_t *px_art_glyph(uint32_t cp, int mul)
{
    int id = px_art_from_codepoint(cp);
    return id < 0 ? NULL : &get((uint32_t)id, PX_ART_SMALL | pixeon_emoji[id].poster_frame, mul, false)->dsc;
}

bool px_art_stamp(int id,int frame,uint8_t *dst,int side)
{
    cell_t c;
    if (id<0 || id>=PIXEON_ASSET_COUNT || !dst || (side!=32 && side!=64) ||
        !cell(id,frame,&c) || c.cw>64 || c.ch>64) return false;
    unsigned count=c.cw*c.ch;
    uint8_t *lum=calloc(count,2);
    if (!lum) return false;
    compose(lum,lum+count,id,frame,MODE_TONE);
    int w=LV_MIN(side,c.cw),h=LV_MIN(side,c.ch);
    for (int y=0;y<h;y++) for (int x=0;x<w;x++) {
        int src=y*c.ch/h*c.cw+x*c.cw/w;
        if (lum[count+src]) {
            int i=((side-h)/2+y)*side+(side-w)/2+x, shift=2*(i%4);
            dst[i/4]=(dst[i/4]&~(3<<shift))|((3-lum[src]/85)<<shift);
        }
    }
    free(lum);
    return true;
}

/* The 48 x 58 wardrobe canvas leaves headroom for the tallest hat. In a
 * square avatar fit the visible layers, keeping their shared anchor points.
 * Measure only on a cache miss. Scene sprites keep their original baseline. */
static lv_area_t portrait_bounds(const px_part_t *parts,int count)
{
    lv_area_t a={48,58,-1,-1};
    for(int i=0;i<count;i++){
        const px_part_t *p=parts+i;
        const entry_t *piece=get(p->id,p->frame,1,false);
        int w=piece->dsc.header.w,h=piece->dsc.header.h;
        for(int y=0;y<h;y++) for(int x=0;x<w;x++){
            if(!piece->px[2*(y*w+x)+1])continue;
            a.x1=LV_MIN(a.x1,p->x+x);
            a.y1=LV_MIN(a.y1,p->y+y);
            a.x2=LV_MAX(a.x2,p->x+x);
            a.y2=LV_MAX(a.y2,p->y+y);
        }
    }
    return a;
}

/* A single full-body sprite at every size. Composite from the packed sheets
 * in layer order. Nearest-neighbour sampling keeps all edges on the grid. */
void px_art_bird(lv_layer_t *l,const uint8_t outfit[6],const px_part_t *parts,int n,
                 int x,int y,int height,bool mirror,px_bird_pose_t style)
{
    bool nap=style==PX_BIRD_NAP,portrait=style==PX_BIRD_PORTRAIT;
    uint32_t key=0x80000000u;
    static const unsigned shifts[6]={0,4,11,16,21,26};
    for(int i=0;i<6;i++) key|=(uint32_t)outfit[i]<<shifts[i];
    unsigned mode=mono?MODE_INK:MODE_TONE;
    if(mirror) key|=0x40000000u;
    int pose=height | (nap?0x8000:portrait?0x4000:0);
    clock_++;
    for(entry_t *e=cache;e;e=e->next) {
        if(e->what==key && e->frame==pose && e->mul==1 && e->mode==mode) {
            e->used=clock_; put(l,e,x,y); return;
        }
    }
    int w=48*height/58;
    int sx=0,sy=0,sw=48,sh=58;
    if(portrait){
        lv_area_t ink=portrait_bounds(parts,n);
        int iw=lv_area_get_width(&ink),ih=lv_area_get_height(&ink);
        if(iw<=0 || ih<=0)return;
        sw=sh=LV_MAX(iw,ih);
        sx=ink.x1-(sw-iw)/2;
        sy=ink.y1-(sh-ih)/2;
        w=height;
    }
    uint32_t bytes=(uint32_t)w*height*2;
    entry_t *e=calloc(1,sizeof *e+bytes);
    if(!e) return;
    for(int i=0;i<n;i++) {
        const px_part_t *p=parts+i;
        const entry_t *piece=get(p->id,p->frame,1,false);
        int pw=piece->dsc.header.w,ph=piece->dsc.header.h;
        for(int row=0;row<height;row++) {
            int v=sy+(2*row+1)*sh/(2*height)-p->y;
            if(v<0 || v>=ph) continue;
            for(int col=0;col<w;col++) {
                int u=sx+(2*col+1)*sw/(2*w)-p->x;
                if(u<0 || u>=pw) continue;
                const uint8_t *in=piece->px+2*(v*pw+u);
                if(in[1]) memcpy(e->px+2*(row*w+(mirror?w-1-col:col)),in,2);
            }
        }
    }
    /* Keep the silhouette readable against the skyline. Mark the rim with
     * temporary alpha 1 so it cannot expand into the next row. */
    if(nap || (mirror && height>=116)) {
        int r=height/116;
        /* The standing pose ends at row 56. Leave the padding below its
         * toes transparent so the white rim never lifts it off the perch. */
        int rows=nap ? height : height*57/58;
        for(int j=0;j<rows;j++) for(int i=0;i<w;i++) {
            int a=2*(j*w+i);
            if(e->px[a+1]) continue;
            if((i>=r && e->px[a+1-2*r]==255) || (i+r<w && e->px[a+1+2*r]==255) ||
               (j>=r && e->px[a+1-2*r*w]==255) || (j+r<height && e->px[a+1+2*r*w]==255)) {
                e->px[a]=255; e->px[a+1]=1;
            }
        }
        for(uint32_t a=1;a<bytes;a+=2) if(e->px[a]) e->px[a]=255;
    }
    record(e,key,pose,1,mode,bytes,w,height);
    put(l,e,x,y);
}
