/* Shared portrait metrics. Dimensions are physical panel pixels. The reference
 * handheld uses a 240 by 400 logical canvas. The display profile chooses the
 * pixel multiplier; all spare room belongs to the controls, never to a bitmap. */
#pragma once

typedef struct {
    int header, dock, icon_scale;
} px_chrome_t;

static px_chrome_t handheld_chrome(void)
{
    return (px_chrome_t){
        .header=U(34),
        .dock=U(48),
        .icon_scale=px_s+px_s/2
    };
}

/* The outside margins stay equal even for odd panel widths. Compute both
 * edges separately so rounding never clips the final row or column. */
typedef struct { int x,y,w,h; } px_tile_rect_t;
static px_tile_rect_t tile_rect(int w,int h,int top,int bottom,int columns,int rows,int index)
{
    int margin=U(8), gap=U(5);
    int dx=w-2*margin+gap, dy=h-top-bottom+gap;
    int col=index%columns, row=index/columns;
    int x=dx*col/columns, y=dy*row/rows;
    return (px_tile_rect_t){margin+x,top+y,dx*(col+1)/columns-x-gap,dy*(row+1)/rows-y-gap};
}
