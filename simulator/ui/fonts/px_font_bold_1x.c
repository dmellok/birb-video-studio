/*******************************************************************************
 * Size: 13 px
 * Bpp: 1
 * Opts: --font third_party/atkinson/AtkinsonHyperlegible-Bold.ttf --size 13 --bpp 1 --format lvgl -r 0x20-0x7E -r 0xA0-0xFF -r 0x152-0x153 -r 0x2013-0x2014 -r 0x2018-0x201D -r 0x2026 -r 0x20AC --no-compress --lv-font-name px_font_bold_1x -o ui/fonts/px_font_bold_1x.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef PX_FONT_BOLD_1X
#define PX_FONT_BOLD_1X 1
#endif

#if PX_FONT_BOLD_1X

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xff, 0xf0, 0xc0,

    /* U+0022 "\"" */
    0xff, 0xf0,

    /* U+0023 "#" */
    0x19, 0x6, 0xc7, 0xfc, 0xcc, 0x33, 0xc, 0xcf,
    0xf8, 0xc8, 0x36, 0x0,

    /* U+0024 "$" */
    0x10, 0xfb, 0xfe, 0x8f, 0xf, 0x87, 0xab, 0xfe,
    0xf8, 0x40,

    /* U+0025 "%" */
    0x70, 0x8d, 0x88, 0xd9, 0xd, 0xa0, 0x76, 0xe0,
    0x5b, 0x9, 0xb1, 0x1b, 0x10, 0xe0,

    /* U+0026 "&" */
    0x3c, 0x33, 0x19, 0x8f, 0xc3, 0xc3, 0xcf, 0xf7,
    0x9e, 0xc7, 0x3f, 0xc0,

    /* U+0027 "'" */
    0xfc,

    /* U+0028 "(" */
    0x66, 0xcc, 0xcc, 0xcc, 0x66, 0x30,

    /* U+0029 ")" */
    0x66, 0x33, 0x33, 0x33, 0x66, 0xc0,

    /* U+002A "*" */
    0x23, 0x88, 0xa0,

    /* U+002B "+" */
    0x30, 0x60, 0xc7, 0xf3, 0x6, 0xc, 0x0,

    /* U+002C "," */
    0xf6,

    /* U+002D "-" */
    0xf0,

    /* U+002E "." */
    0xc0,

    /* U+002F "/" */
    0x18, 0x61, 0x8c, 0x31, 0xc6, 0x18, 0xc0,

    /* U+0030 "0" */
    0x38, 0xdb, 0x9f, 0xbd, 0x79, 0xf3, 0xb2, 0x38,

    /* U+0031 "1" */
    0x3f, 0x33, 0x33, 0x33, 0x30,

    /* U+0032 "2" */
    0x7d, 0xcc, 0x18, 0x30, 0xe3, 0x8e, 0x38, 0xfe,

    /* U+0033 "3" */
    0x7d, 0x8c, 0x18, 0x73, 0xc1, 0xc1, 0xe3, 0x7c,

    /* U+0034 "4" */
    0xc, 0x38, 0xf1, 0xe6, 0xd9, 0xbf, 0x86, 0xc,

    /* U+0035 "5" */
    0x7e, 0x83, 0x7, 0xe4, 0x60, 0xc1, 0xe3, 0x7c,

    /* U+0036 "6" */
    0x3c, 0xc3, 0x7, 0xec, 0x78, 0xf1, 0xa3, 0x3c,

    /* U+0037 "7" */
    0xfe, 0x1c, 0x30, 0x61, 0x83, 0xe, 0x18, 0x70,

    /* U+0038 "8" */
    0x38, 0xd9, 0xb3, 0xec, 0x78, 0xf1, 0xf7, 0x38,

    /* U+0039 "9" */
    0x7b, 0x3c, 0xf3, 0xcd, 0xe1, 0x8c, 0x30,

    /* U+003A ":" */
    0xc0, 0xc,

    /* U+003B ";" */
    0xc0, 0x3d, 0x80,

    /* U+003C "<" */
    0x6, 0x3d, 0xe6, 0x7, 0x83, 0xc1, 0x80,

    /* U+003D "=" */
    0xfe, 0x0, 0x7, 0xf0,

    /* U+003E ">" */
    0x81, 0xc1, 0xf0, 0x73, 0xde, 0x30, 0x0,

    /* U+003F "?" */
    0x7d, 0xcc, 0x18, 0x71, 0xc7, 0xc, 0x0, 0x30,

    /* U+0040 "@" */
    0x1e, 0x31, 0xb7, 0x76, 0x9b, 0x4d, 0xa7, 0x6c,
    0xc0, 0x3c, 0x0,

    /* U+0041 "A" */
    0x1c, 0xe, 0xd, 0x86, 0xc3, 0x63, 0xb9, 0xfc,
    0xc6, 0xc1, 0x80,

    /* U+0042 "B" */
    0xfd, 0x8f, 0x1e, 0x3f, 0xd8, 0xf1, 0xe3, 0xfc,

    /* U+0043 "C" */
    0x3e, 0x67, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0x63,
    0x3e,

    /* U+0044 "D" */
    0xfc, 0xc6, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc6,
    0xfc,

    /* U+0045 "E" */
    0xff, 0x83, 0x6, 0xf, 0x98, 0x30, 0x60, 0xfe,

    /* U+0046 "F" */
    0xff, 0xc, 0x30, 0xff, 0xc, 0x30, 0xc0,

    /* U+0047 "G" */
    0x3e, 0x66, 0xc0, 0xc0, 0xcf, 0xc3, 0xc3, 0x67,
    0x3f,

    /* U+0048 "H" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xc3, 0xc3, 0xc3,
    0xc3,

    /* U+0049 "I" */
    0xf6, 0x66, 0x66, 0x66, 0xf0,

    /* U+004A "J" */
    0x6, 0xc, 0x18, 0x30, 0x60, 0xc1, 0xb3, 0x7c,

    /* U+004B "K" */
    0xc6, 0xcc, 0xd8, 0xf8, 0xf8, 0xf8, 0xcc, 0xce,
    0xc6,

    /* U+004C "L" */
    0xc3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xfc,

    /* U+004D "M" */
    0xe1, 0xfc, 0xff, 0x3f, 0xcf, 0xd2, 0xf7, 0xbd,
    0xef, 0x33, 0xcc, 0xc0,

    /* U+004E "N" */
    0xe3, 0xe3, 0xf3, 0xf3, 0xdb, 0xcf, 0xcf, 0xc7,
    0xc7,

    /* U+004F "O" */
    0x3e, 0x31, 0xb0, 0x78, 0x3c, 0x1e, 0xf, 0x6,
    0xc6, 0x3e, 0x0,

    /* U+0050 "P" */
    0xfd, 0x8f, 0x1e, 0x3f, 0xd8, 0x30, 0x60, 0xc0,

    /* U+0051 "Q" */
    0x3e, 0x18, 0xcc, 0x13, 0x6, 0xc5, 0xb3, 0xec,
    0x79, 0x8c, 0x3f, 0x80, 0x20,

    /* U+0052 "R" */
    0xfd, 0x8f, 0x1e, 0x3f, 0xdb, 0x33, 0x67, 0xc6,

    /* U+0053 "S" */
    0x7d, 0x9b, 0x7, 0xc7, 0xe7, 0xc1, 0xe3, 0x78,

    /* U+0054 "T" */
    0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18,

    /* U+0055 "U" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0x7c,

    /* U+0056 "V" */
    0xc3, 0x63, 0x67, 0x66, 0x36, 0x36, 0x3c, 0x1c,
    0x1c,

    /* U+0057 "W" */
    0xc6, 0x79, 0xcd, 0xb9, 0xb7, 0xb6, 0xbc, 0xd7,
    0x8e, 0x71, 0xce, 0x39, 0x80,

    /* U+0058 "X" */
    0x63, 0x3b, 0x8d, 0x83, 0x81, 0xc0, 0xf0, 0xd8,
    0xee, 0xe3, 0x80,

    /* U+0059 "Y" */
    0xc3, 0x66, 0x66, 0x3c, 0x3c, 0x18, 0x18, 0x18,
    0x18,

    /* U+005A "Z" */
    0xfe, 0x1c, 0x70, 0xc3, 0x86, 0x1c, 0x70, 0xfe,

    /* U+005B "[" */
    0xfc, 0xcc, 0xcc, 0xcc, 0xcc, 0xf0,

    /* U+005C "\\" */
    0xc1, 0x86, 0x8, 0x30, 0xc1, 0x86, 0x18,

    /* U+005D "]" */
    0xf3, 0x33, 0x33, 0x33, 0x33, 0xf0,

    /* U+005E "^" */
    0x31, 0xc7, 0xb6, 0xcc,

    /* U+005F "_" */
    0xf8,

    /* U+0060 "`" */
    0xb0,

    /* U+0061 "a" */
    0x79, 0x30, 0xdf, 0xcf, 0x37, 0xc0,

    /* U+0062 "b" */
    0xc1, 0x83, 0xf7, 0x7c, 0x78, 0xf1, 0xf7, 0xfc,

    /* U+0063 "c" */
    0x7b, 0x3c, 0x30, 0xc3, 0x27, 0xc0,

    /* U+0064 "d" */
    0x6, 0xd, 0xff, 0x7c, 0x78, 0xf1, 0xf7, 0x7e,

    /* U+0065 "e" */
    0x38, 0xcb, 0x1f, 0xfc, 0xc, 0xf, 0x0,

    /* U+0066 "f" */
    0x76, 0x6f, 0x66, 0x66, 0x66,

    /* U+0067 "g" */
    0x7f, 0xdf, 0x1e, 0x3c, 0x7c, 0xdf, 0x83, 0x46,
    0xf8,

    /* U+0068 "h" */
    0xc3, 0xf, 0xb3, 0xcf, 0x3c, 0xf3, 0xcc,

    /* U+0069 "i" */
    0x60, 0x76, 0xdb, 0x6c,

    /* U+006A "j" */
    0x30, 0x3, 0x33, 0x33, 0x33, 0x3e,

    /* U+006B "k" */
    0xc1, 0x83, 0x36, 0xcf, 0x1e, 0x3e, 0x6e, 0xcc,

    /* U+006C "l" */
    0xcc, 0xcc, 0xcc, 0xcc, 0xf0,

    /* U+006D "m" */
    0xff, 0xb3, 0x3c, 0xcf, 0x33, 0xcc, 0xf3, 0x3c,
    0xcc,

    /* U+006E "n" */
    0xfb, 0x3c, 0xf3, 0xcf, 0x3c, 0xc0,

    /* U+006F "o" */
    0x39, 0xdf, 0x1e, 0x3c, 0x6d, 0x8e, 0x0,

    /* U+0070 "p" */
    0xfd, 0xdf, 0x1e, 0x3c, 0x7d, 0xff, 0x60, 0xc0,

    /* U+0071 "q" */
    0x7e, 0x77, 0x31, 0x98, 0xcc, 0x67, 0x71, 0xf8,
    0xc, 0x7, 0x80,

    /* U+0072 "r" */
    0xfc, 0xcc, 0xcc, 0xc0,

    /* U+0073 "s" */
    0x7b, 0x2f, 0x3f, 0x3f, 0x37, 0x80,

    /* U+0074 "t" */
    0x66, 0xf6, 0x66, 0x66, 0x70,

    /* U+0075 "u" */
    0xcf, 0x3c, 0xf3, 0xcf, 0x37, 0xc0,

    /* U+0076 "v" */
    0xc7, 0x99, 0xb3, 0x67, 0x87, 0xe, 0x0,

    /* U+0077 "w" */
    0xcd, 0xee, 0xd7, 0x6e, 0xb7, 0x53, 0xb9, 0xcc,

    /* U+0078 "x" */
    0x6c, 0xd8, 0xe1, 0xc3, 0x8d, 0xbb, 0x80,

    /* U+0079 "y" */
    0xc6, 0xd9, 0xb3, 0x63, 0x87, 0xe, 0x18, 0x60,

    /* U+007A "z" */
    0xfc, 0x73, 0x8c, 0x73, 0x8f, 0xc0,

    /* U+007B "{" */
    0x36, 0x66, 0x6c, 0x66, 0x66, 0x30,

    /* U+007C "|" */
    0xff, 0xff, 0xfc,

    /* U+007D "}" */
    0xe1, 0x8c, 0x63, 0xc, 0xc6, 0x31, 0xb8,

    /* U+007E "~" */
    0xe6, 0x70,

    /* U+00A0 " " */
    0x0,

    /* U+00A1 "¡" */
    0xc3, 0xff, 0xc0,

    /* U+00A2 "¢" */
    0x11, 0xff, 0xf4, 0xd3, 0x47, 0xde, 0x10,

    /* U+00A3 "£" */
    0x7d, 0x8b, 0x3, 0xf, 0x86, 0xc, 0x30, 0xfe,
    0x0,

    /* U+00A4 "¤" */
    0xff, 0x3c, 0xf3, 0xcf, 0xf8, 0x0,

    /* U+00A5 "¥" */
    0x63, 0x39, 0x8d, 0x83, 0xc1, 0xc1, 0xf0, 0x30,
    0x7c, 0xc, 0x0,

    /* U+00A6 "¦" */
    0xff, 0x3, 0xfc,

    /* U+00A7 "§" */
    0x3c, 0x60, 0x70, 0x7c, 0x5e, 0x66, 0x7e, 0x1c,
    0xe, 0x26, 0x3c,

    /* U+00A8 "¨" */
    0xf0,

    /* U+00A9 "©" */
    0x1c, 0x31, 0x90, 0x53, 0x9b, 0xd, 0x86, 0xc2,
    0xba, 0x63, 0xe, 0x0,

    /* U+00AA "ª" */
    0xe2, 0xff,

    /* U+00AB "«" */
    0x7e, 0xdb, 0x66, 0xc6, 0xcf, 0xc0,

    /* U+00AC "¬" */
    0xfe, 0xc, 0x18, 0x30, 0x60,

    /* U+00AD "­" */
    0xf0,

    /* U+00AE "®" */
    0x1c, 0x31, 0x90, 0x53, 0x99, 0x2c, 0xe6, 0x52,
    0xae, 0x63, 0xe, 0x0,

    /* U+00AF "¯" */
    0xf0,

    /* U+00B0 "°" */
    0x69, 0x96,

    /* U+00B1 "±" */
    0x30, 0x63, 0xf9, 0x80, 0x0, 0x3f, 0x80,

    /* U+00B2 "²" */
    0x71, 0x34, 0xf0,

    /* U+00B3 "³" */
    0xe2, 0x62, 0xe0,

    /* U+00B4 "´" */
    0x28,

    /* U+00B5 "µ" */
    0xcd, 0x9b, 0x36, 0x6c, 0xd9, 0xbf, 0xe0, 0xc0,

    /* U+00B6 "¶" */
    0x7f, 0xcb, 0x97, 0x26, 0x44, 0x89, 0x12, 0x24,
    0x48, 0x90,

    /* U+00B7 "·" */
    0xc0,

    /* U+00B8 "¸" */
    0x4f, 0x80,

    /* U+00B9 "¹" */
    0x75, 0x40,

    /* U+00BA "º" */
    0xe9, 0x9e,

    /* U+00BB "»" */
    0xd8, 0xd9, 0xfb, 0xf6, 0xdb, 0x0,

    /* U+00BC "¼" */
    0x63, 0x73, 0x19, 0x8d, 0x87, 0xd8, 0xdc, 0xd6,
    0x6f, 0x61, 0x80,

    /* U+00BD "½" */
    0x63, 0x38, 0x86, 0x61, 0xb0, 0x6f, 0xc6, 0x33,
    0xc, 0xc4, 0x63, 0xc0,

    /* U+00BE "¾" */
    0xe1, 0x88, 0xc6, 0x20, 0x98, 0xec, 0xc2, 0x71,
    0xac, 0xcf, 0x20, 0xc0,

    /* U+00BF "¿" */
    0x18, 0x0, 0x61, 0xc7, 0x1c, 0x30, 0x67, 0x7c,

    /* U+00C0 "À" */
    0x10, 0xc, 0x0, 0x3, 0x81, 0xc1, 0xb0, 0xd8,
    0x6c, 0x77, 0x3f, 0x98, 0xd8, 0x30,

    /* U+00C1 "Á" */
    0x4, 0x6, 0x0, 0x3, 0x81, 0xc1, 0xb0, 0xd8,
    0x6c, 0x77, 0x3f, 0x98, 0xd8, 0x30,

    /* U+00C2 "Â" */
    0x8, 0x1b, 0x0, 0x3, 0x81, 0xc1, 0xb0, 0xd8,
    0x6c, 0x77, 0x3f, 0x98, 0xd8, 0x30,

    /* U+00C3 "Ã" */
    0x1a, 0x17, 0x0, 0x3, 0x81, 0xc1, 0xb0, 0xd8,
    0x6c, 0x77, 0x3f, 0x98, 0xd8, 0x30,

    /* U+00C4 "Ä" */
    0x3c, 0x0, 0x18, 0x18, 0x3c, 0x3c, 0x7e, 0x66,
    0x7e, 0xc3, 0xc3,

    /* U+00C5 "Å" */
    0xc, 0xa, 0x5, 0x3, 0x81, 0xc0, 0xf0, 0xd8,
    0x6e, 0x33, 0x3f, 0x98, 0x7c, 0x30,

    /* U+00C6 "Æ" */
    0x3, 0xf8, 0x38, 0x3, 0xc0, 0x1e, 0x1, 0xbe,
    0x19, 0x80, 0xfc, 0xc, 0x60, 0xc3, 0xf8,

    /* U+00C7 "Ç" */
    0x3e, 0x63, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0x63,
    0x3e, 0x18, 0x18,

    /* U+00C8 "È" */
    0x60, 0x60, 0x7, 0xfc, 0x18, 0x30, 0x7c, 0xc1,
    0x83, 0x7, 0xf0,

    /* U+00C9 "É" */
    0x8, 0x30, 0x7, 0xfc, 0x18, 0x30, 0x7c, 0xc1,
    0x83, 0x7, 0xf0,

    /* U+00CA "Ê" */
    0x30, 0xd0, 0x7, 0xfc, 0x18, 0x30, 0x7c, 0xc1,
    0x83, 0x7, 0xf0,

    /* U+00CB "Ë" */
    0x6c, 0x3, 0xfe, 0xc, 0x18, 0x3e, 0x60, 0xc1,
    0x83, 0xf8,

    /* U+00CC "Ì" */
    0xc6, 0xf, 0x66, 0x66, 0x66, 0x6f,

    /* U+00CD "Í" */
    0x32, 0xf, 0x66, 0x66, 0x66, 0x6f,

    /* U+00CE "Î" */
    0x6f, 0xf, 0x66, 0x66, 0x66, 0x6f,

    /* U+00CF "Ï" */
    0xd8, 0x3e, 0xc6, 0x31, 0x8c, 0x63, 0x3e,

    /* U+00D0 "Ð" */
    0x3e, 0x19, 0x8c, 0x66, 0x3f, 0x99, 0x8c, 0xc6,
    0x66, 0x3e, 0x0,

    /* U+00D1 "Ñ" */
    0x32, 0x2c, 0x0, 0xe3, 0xe3, 0xf3, 0xf3, 0xdb,
    0xcf, 0xcf, 0xc7, 0xc7,

    /* U+00D2 "Ò" */
    0x0, 0x8, 0x6, 0x0, 0x3, 0xe3, 0x1b, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x6c, 0x63, 0xe0,

    /* U+00D3 "Ó" */
    0x0, 0x2, 0x3, 0x0, 0x3, 0xe3, 0x1b, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x6c, 0x63, 0xe0,

    /* U+00D4 "Ô" */
    0x8, 0xe, 0xd, 0x80, 0x3, 0xe3, 0x1b, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x6c, 0x63, 0xe0,

    /* U+00D5 "Õ" */
    0x3a, 0x16, 0x0, 0x7, 0xc6, 0x36, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D6 "Ö" */
    0x36, 0x0, 0x0, 0x7, 0xc6, 0x36, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D7 "×" */
    0x6, 0xfe, 0xef, 0xec, 0x0,

    /* U+00D8 "Ø" */
    0x3f, 0x31, 0xb1, 0xf9, 0xbd, 0x9f, 0x8f, 0xc6,
    0xc6, 0x7e, 0x0,

    /* U+00D9 "Ù" */
    0x0, 0x40, 0xc0, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x37, 0xc0,

    /* U+00DA "Ú" */
    0x0, 0x10, 0x60, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x37, 0xc0,

    /* U+00DB "Û" */
    0x10, 0x70, 0xa0, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x37, 0xc0,

    /* U+00DC "Ü" */
    0x6c, 0x0, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1b, 0xe0,

    /* U+00DD "Ý" */
    0xc, 0xc, 0x0, 0xc3, 0x66, 0x66, 0x3c, 0x3c,
    0x18, 0x18, 0x18, 0x18,

    /* U+00DE "Þ" */
    0xc1, 0x83, 0xf6, 0x3c, 0x78, 0xff, 0x60, 0xc0,

    /* U+00DF "ß" */
    0x7d, 0x8f, 0x1e, 0xec, 0x78, 0xf1, 0xe3, 0xdc,

    /* U+00E0 "à" */
    0x60, 0xc0, 0x1e, 0x4c, 0x37, 0xf3, 0xcd, 0xf0,

    /* U+00E1 "á" */
    0x8, 0x40, 0x1e, 0x4c, 0x37, 0xf3, 0xcd, 0xf0,

    /* U+00E2 "â" */
    0x31, 0xe0, 0x1e, 0x4c, 0x37, 0xf3, 0xcd, 0xf0,

    /* U+00E3 "ã" */
    0x7c, 0x7, 0x93, 0xd, 0xfc, 0xf3, 0x7c,

    /* U+00E4 "ä" */
    0x6c, 0x0, 0x1e, 0x4c, 0x37, 0xf3, 0xcd, 0xf0,

    /* U+00E5 "å" */
    0x30, 0xa3, 0x0, 0x79, 0x30, 0xdf, 0xcf, 0x37,
    0xc0,

    /* U+00E6 "æ" */
    0x7f, 0x89, 0xc8, 0x31, 0xbf, 0xfc, 0xc1, 0x98,
    0x1f, 0xf0,

    /* U+00E7 "ç" */
    0x7b, 0x3c, 0x30, 0xc3, 0x27, 0xcc, 0x30,

    /* U+00E8 "è" */
    0x20, 0x60, 0x1, 0xc6, 0x58, 0xff, 0xe0, 0x60,
    0x78,

    /* U+00E9 "é" */
    0x8, 0x30, 0x1, 0xc6, 0x58, 0xff, 0xe0, 0x60,
    0x78,

    /* U+00EA "ê" */
    0x10, 0xd8, 0x1, 0xc6, 0x58, 0xff, 0xe0, 0x60,
    0x78,

    /* U+00EB "ë" */
    0x6c, 0x0, 0x1, 0xc4, 0x58, 0xff, 0xe0, 0x44,
    0x78,

    /* U+00EC "ì" */
    0x98, 0x76, 0xdb, 0x6c,

    /* U+00ED "í" */
    0x26, 0xe, 0x66, 0x66, 0x66,

    /* U+00EE "î" */
    0x32, 0xc0, 0xe3, 0x18, 0xc6, 0x31, 0x80,

    /* U+00EF "ï" */
    0xf0, 0x73, 0x33, 0x33, 0x30,

    /* U+00F0 "ð" */
    0x3c, 0x38, 0x78, 0x37, 0xfc, 0xf1, 0xe3, 0xe4,
    0xf0,

    /* U+00F1 "ñ" */
    0x7c, 0xf, 0xb3, 0xcf, 0x3c, 0xf3, 0xcc,

    /* U+00F2 "ò" */
    0x20, 0x60, 0x1, 0xce, 0xf8, 0xf1, 0xe3, 0x6c,
    0x70,

    /* U+00F3 "ó" */
    0x8, 0x30, 0x1, 0xce, 0xf8, 0xf1, 0xe3, 0x6c,
    0x70,

    /* U+00F4 "ô" */
    0x10, 0xd8, 0x1, 0xce, 0xf8, 0xf1, 0xe3, 0x6c,
    0x70,

    /* U+00F5 "õ" */
    0x7c, 0x0, 0xe7, 0x7c, 0x78, 0xf1, 0xb6, 0x38,

    /* U+00F6 "ö" */
    0x6c, 0x0, 0x1, 0xce, 0xf8, 0xf1, 0xe3, 0x6c,
    0x70,

    /* U+00F7 "÷" */
    0x30, 0x0, 0x7, 0xf0, 0x0, 0xc, 0x0,

    /* U+00F8 "ø" */
    0x3c, 0x9f, 0x7f, 0xbe, 0x7d, 0xbe, 0x0,

    /* U+00F9 "ù" */
    0x60, 0x80, 0x33, 0xcf, 0x3c, 0xf3, 0xcd, 0xf0,

    /* U+00FA "ú" */
    0x18, 0x40, 0x33, 0xcf, 0x3c, 0xf3, 0xcd, 0xf0,

    /* U+00FB "û" */
    0x31, 0xe0, 0x33, 0xcf, 0x3c, 0xf3, 0xcd, 0xf0,

    /* U+00FC "ü" */
    0x78, 0x0, 0x33, 0xcf, 0x3c, 0xf3, 0xcd, 0xf0,

    /* U+00FD "ý" */
    0x8, 0x30, 0x6, 0x36, 0xcd, 0x9b, 0x1c, 0x38,
    0x70, 0x43, 0x80,

    /* U+00FE "þ" */
    0xc1, 0x83, 0xf7, 0x7c, 0x78, 0xf1, 0xf7, 0xfd,
    0x83, 0x0,

    /* U+00FF "ÿ" */
    0x78, 0x0, 0x33, 0xcd, 0xe7, 0x9e, 0x30, 0xc3,
    0x38,

    /* U+0152 "Œ" */
    0x3f, 0xfb, 0x1c, 0x30, 0x61, 0x83, 0xc, 0x1f,
    0x60, 0xc3, 0x6, 0xc, 0x70, 0x3f, 0xf8,

    /* U+0153 "œ" */
    0x3f, 0xce, 0xf2, 0xc6, 0x3c, 0x7f, 0xc6, 0x6,
    0xf0, 0x3f, 0xe0,

    /* U+2013 "–" */
    0xfc,

    /* U+2014 "—" */
    0xff, 0xc0,

    /* U+2018 "‘" */
    0x6f,

    /* U+2019 "’" */
    0xf6,

    /* U+201A "‚" */
    0xf6,

    /* U+201C "“" */
    0x4c, 0xb7, 0xb0,

    /* U+201D "”" */
    0xde, 0xd3, 0x20,

    /* U+2026 "…" */
    0xcc, 0xc0,

    /* U+20AC "€" */
    0x1e, 0x33, 0x70, 0xfc, 0x60, 0xf8, 0x70, 0x33,
    0x1e
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 67, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 59, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 85, .box_w = 4, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 6, .adv_w = 163, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 18, .adv_w = 129, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 28, .adv_w = 203, .box_w = 12, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 42, .adv_w = 146, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 54, .adv_w = 46, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 55, .adv_w = 76, .box_w = 4, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 61, .adv_w = 76, .box_w = 4, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 67, .adv_w = 90, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 70, .adv_w = 129, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 77, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 78, .adv_w = 78, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 79, .adv_w = 51, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 80, .adv_w = 92, .box_w = 6, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 87, .adv_w = 136, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 95, .adv_w = 93, .box_w = 4, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 100, .adv_w = 122, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 108, .adv_w = 126, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 116, .adv_w = 130, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 124, .adv_w = 127, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 132, .adv_w = 131, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 140, .adv_w = 113, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 148, .adv_w = 130, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 117, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 163, .adv_w = 51, .box_w = 2, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 165, .adv_w = 51, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 168, .adv_w = 119, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 175, .adv_w = 129, .box_w = 7, .box_h = 4, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 179, .adv_w = 119, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 194, .adv_w = 157, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 205, .adv_w = 144, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 216, .adv_w = 133, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 224, .adv_w = 140, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 233, .adv_w = 143, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 242, .adv_w = 121, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 250, .adv_w = 113, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 257, .adv_w = 150, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 266, .adv_w = 141, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 275, .adv_w = 95, .box_w = 4, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 280, .adv_w = 116, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 288, .adv_w = 137, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 297, .adv_w = 112, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 304, .adv_w = 175, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 316, .adv_w = 146, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 325, .adv_w = 159, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 336, .adv_w = 130, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 344, .adv_w = 162, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 357, .adv_w = 136, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 365, .adv_w = 129, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 373, .adv_w = 128, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 382, .adv_w = 138, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 390, .adv_w = 136, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 399, .adv_w = 184, .box_w = 11, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 412, .adv_w = 145, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 423, .adv_w = 143, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 432, .adv_w = 129, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 440, .adv_w = 69, .box_w = 4, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 446, .adv_w = 92, .box_w = 6, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 453, .adv_w = 69, .box_w = 4, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 459, .adv_w = 123, .box_w = 6, .box_h = 5, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 463, .adv_w = 89, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 464, .adv_w = 65, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 465, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 471, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 479, .adv_w = 108, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 485, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 493, .adv_w = 118, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 500, .adv_w = 76, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 505, .adv_w = 124, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 514, .adv_w = 119, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 521, .adv_w = 66, .box_w = 3, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 525, .adv_w = 54, .box_w = 4, .box_h = 12, .ofs_x = -1, .ofs_y = -2},
    {.bitmap_index = 531, .adv_w = 118, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 539, .adv_w = 65, .box_w = 4, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 544, .adv_w = 184, .box_w = 10, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 553, .adv_w = 119, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 559, .adv_w = 119, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 566, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 574, .adv_w = 125, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 585, .adv_w = 77, .box_w = 4, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 589, .adv_w = 111, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 595, .adv_w = 79, .box_w = 4, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 600, .adv_w = 119, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 606, .adv_w = 109, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 613, .adv_w = 150, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 621, .adv_w = 111, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 628, .adv_w = 108, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 636, .adv_w = 107, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 642, .adv_w = 77, .box_w = 4, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 648, .adv_w = 49, .box_w = 2, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 651, .adv_w = 77, .box_w = 5, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 658, .adv_w = 111, .box_w = 6, .box_h = 2, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 660, .adv_w = 67, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 661, .adv_w = 59, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 664, .adv_w = 108, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 671, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 680, .adv_w = 124, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 686, .adv_w = 143, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 697, .adv_w = 45, .box_w = 2, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 700, .adv_w = 120, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 711, .adv_w = 94, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 712, .adv_w = 166, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 724, .adv_w = 82, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 726, .adv_w = 139, .box_w = 7, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 732, .adv_w = 129, .box_w = 7, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 737, .adv_w = 73, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 738, .adv_w = 166, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 750, .adv_w = 84, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 751, .adv_w = 84, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 753, .adv_w = 129, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 760, .adv_w = 85, .box_w = 4, .box_h = 5, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 763, .adv_w = 86, .box_w = 4, .box_h = 5, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 766, .adv_w = 65, .box_w = 3, .box_h = 2, .ofs_x = 0, .ofs_y = 8},
    {.bitmap_index = 767, .adv_w = 123, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 775, .adv_w = 107, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 785, .adv_w = 63, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 786, .adv_w = 67, .box_w = 3, .box_h = 3, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 788, .adv_w = 61, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 790, .adv_w = 85, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 792, .adv_w = 139, .box_w = 7, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 798, .adv_w = 177, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 809, .adv_w = 178, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 821, .adv_w = 199, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 833, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 841, .adv_w = 144, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 855, .adv_w = 144, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 869, .adv_w = 144, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 883, .adv_w = 144, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 897, .adv_w = 144, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 908, .adv_w = 144, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 922, .adv_w = 211, .box_w = 13, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 937, .adv_w = 140, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 948, .adv_w = 121, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 959, .adv_w = 121, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 970, .adv_w = 121, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 981, .adv_w = 121, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 991, .adv_w = 95, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 997, .adv_w = 95, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1003, .adv_w = 95, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1009, .adv_w = 95, .box_w = 5, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1016, .adv_w = 161, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1027, .adv_w = 146, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1039, .adv_w = 159, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1054, .adv_w = 159, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1069, .adv_w = 159, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1084, .adv_w = 159, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1098, .adv_w = 159, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1112, .adv_w = 112, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1117, .adv_w = 159, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1128, .adv_w = 138, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1140, .adv_w = 138, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1152, .adv_w = 138, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1164, .adv_w = 138, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1175, .adv_w = 143, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1187, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1195, .adv_w = 129, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1203, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1211, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1219, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1227, .adv_w = 115, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1234, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1242, .adv_w = 115, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1251, .adv_w = 184, .box_w = 11, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1261, .adv_w = 108, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1268, .adv_w = 118, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1277, .adv_w = 118, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1286, .adv_w = 118, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1295, .adv_w = 118, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1304, .adv_w = 63, .box_w = 3, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1308, .adv_w = 63, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1313, .adv_w = 63, .box_w = 5, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1320, .adv_w = 63, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1325, .adv_w = 123, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1334, .adv_w = 119, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1341, .adv_w = 119, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1350, .adv_w = 119, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1359, .adv_w = 119, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1368, .adv_w = 119, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1376, .adv_w = 119, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1385, .adv_w = 124, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1392, .adv_w = 119, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1399, .adv_w = 119, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1407, .adv_w = 119, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1415, .adv_w = 119, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1423, .adv_w = 119, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1431, .adv_w = 108, .box_w = 7, .box_h = 12, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1442, .adv_w = 124, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1452, .adv_w = 108, .box_w = 6, .box_h = 12, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1461, .adv_w = 221, .box_w = 13, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1476, .adv_w = 195, .box_w = 12, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1487, .adv_w = 106, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1488, .adv_w = 175, .box_w = 10, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1490, .adv_w = 58, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1491, .adv_w = 58, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1492, .adv_w = 58, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1493, .adv_w = 104, .box_w = 5, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1496, .adv_w = 104, .box_w = 5, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1499, .adv_w = 167, .box_w = 10, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1501, .adv_w = 140, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_2[] = {
    0x0, 0x1, 0x1ec1, 0x1ec2, 0x1ec6, 0x1ec7, 0x1ec8, 0x1eca,
    0x1ecb, 0x1ed4, 0x1f5a
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 160, .range_length = 96, .glyph_id_start = 96,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 338, .range_length = 8027, .glyph_id_start = 192,
        .unicode_list = unicode_list_2, .glyph_id_ofs_list = NULL, .list_length = 11, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 2, 3, 2,
    4, 0, 5, 6, 0, 7, 8, 9,
    10, 11, 12, 0, 0, 0, 0, 0,
    0, 0, 13, 14, 15, 16, 17, 18,
    19, 0, 20, 21, 22, 23, 0, 0,
    16, 24, 25, 26, 27, 28, 29, 30,
    31, 32, 33, 34, 0, 0, 0, 0,
    0, 0, 0, 0, 35, 36, 37, 38,
    39, 40, 0, 41, 42, 43, 40, 40,
    0, 0, 44, 45, 46, 47, 48, 49,
    50, 51, 49, 52, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    13, 13, 13, 13, 13, 13, 17, 15,
    17, 17, 17, 17, 20, 20, 20, 20,
    16, 0, 16, 16, 16, 16, 16, 0,
    0, 29, 29, 29, 29, 33, 0, 0,
    40, 40, 40, 40, 40, 40, 37, 35,
    37, 37, 37, 37, 0, 0, 0, 53,
    16, 40, 0, 0, 0, 0, 0, 0,
    0, 48, 48, 48, 48, 49, 0, 49,
    17, 37, 3, 3, 0, 54, 2, 0,
    54, 2, 0
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 2, 0, 0, 3, 4, 3,
    5, 0, 6, 7, 0, 8, 0, 0,
    9, 10, 11, 0, 0, 0, 0, 0,
    0, 0, 12, 0, 13, 0, 0, 0,
    13, 0, 14, 15, 0, 0, 0, 0,
    13, 0, 13, 0, 0, 16, 17, 18,
    19, 20, 21, 22, 0, 0, 0, 0,
    0, 0, 23, 0, 24, 24, 24, 25,
    26, 0, 27, 28, 0, 29, 30, 30,
    24, 31, 24, 32, 33, 34, 35, 36,
    37, 38, 36, 39, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    40, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    12, 12, 12, 12, 12, 12, 41, 13,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 13, 13, 13, 13, 13, 0,
    0, 0, 0, 0, 0, 21, 0, 0,
    23, 23, 23, 23, 23, 23, 23, 24,
    24, 24, 24, 24, 27, 27, 27, 27,
    24, 30, 24, 24, 24, 24, 24, 0,
    24, 35, 35, 35, 35, 36, 0, 36,
    13, 24, 4, 4, 0, 42, 3, 0,
    42, 3, 0
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -10, -6, 6, -11, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -28, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 4, 0, 0, -5, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -16, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -6, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 0, 0, -11, 0, 0,
    0, -8, 7, -10, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -5, 0, 0, 0,
    0, -6, 0, 0, -4, 0, -5, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, -4, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 4, -8, 0, 0, -14,
    -6, -19, -10, 0, -14, 0, 0, 0,
    0, 0, 0, 0, -4, 0, 0, 0,
    0, -9, -5, -8, -9, 4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    0, 0, 0, -4, 0, -4, -6, 0,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -4, 0, 0, 0, 0, 0, 0, 0,
    -5, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -8, 0, -6, 0, -8, 0, -6,
    -4, -4, -10, -4, -6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -4, 0, -15, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -4, 0, 0, 0,
    0, 4, 4, 0, 0, 0, 0, -4,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -8, 0, 0,
    -7, 5, 0, 0, 0, 0, 0, 0,
    -5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -24, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 0, -6, 0, 0,
    -10, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, -4,
    0, 0, 0, 0, 0, 0, 0, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -10, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -7, 0, 0, -12, 0, 0, 0,
    0, 0, 0, 0, -9, -10, -10, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 6,
    -8, 0, 6, -20, 0, -14, -8, 6,
    -19, 0, 2, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, -8,
    -10, 6, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -17, 0, 0, -14, 0, 0, 0,
    0, -6, -4, -4, -6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 6, 0, 0, 0, 0,
    0, 0, 0, 4, -8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 4, -4, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, 0, -4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -14, -8, 0, -22, 6, 4, 8,
    6, 0, 4, 0, -12, -18, 4, -14,
    0, 0, 0, -14, -12, -12, -8, 0,
    -12, 0, 0, 0, 0, 0, -26, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -14, -6, 0,
    -8, 8, 0, 4, 4, 0, 4, 0,
    -8, -10, 0, -10, 0, 0, 0, -4,
    0, 0, -4, 0, 0, 0, 0, 0,
    0, 0, -20, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -10,
    -4, 0, -6, 6, 0, 4, 0, 0,
    3, 0, -6, -5, 0, -6, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -4, -4, 0, -4,
    -4, 0, 0, 0, 0, 0, 0, 0,
    -6, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -14, -10, 0, -12, 4,
    0, 4, 0, 0, 0, 0, -16, -18,
    0, -18, -7, 0, 0, 0, -11, 0,
    -12, 0, -8, 0, 0, -4, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -6, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -10, 0, 0, -6, 0,
    -16, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -14,
    0, -8, -6, -4, -16, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 6, 0, 0, 4, 0, 0, 0,
    -5, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -10, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -12, 0, 0,
    -6, 0, -14, 0, 0, -2, 0, 0,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 9, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 6, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -6, 0, 0, -2, 0, 0, 0,
    0, 0, 0, -2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 5, 0,
    6, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 4,
    0, 0, 5, 0, 0, 0, -6, 0,
    0, 0, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -10, 0, 0,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 0, 0, 0, -3, 0,
    4, 0, 3, 0, 0, 0, 0, 0,
    0, 3, 0, 5, 5, 4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    4, -8, 0, -4, 0, 0, -12, 0,
    0, 0, 0, 0, -2, 0, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 5,
    0, 0, 0, 0, 0, 0, 0, 0,
    -6, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 0, 0, 0, 0, 0,
    2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -15, 0, 0,
    0, 0, -8, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -12, 0, 0, 0, 0,
    0, 0, 0, -4, 0, -4, -4, -2,
    6, 0, 4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 4,
    0, 0, 0, 0, 0, 0, 0, 0,
    -4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 54,
    .right_class_cnt     = 42,
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_classes,
    .kern_scale = 16,
    .cmap_num = 3,
    .bpp = 1,
    .kern_classes = 1,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t px_font_bold_1x = {
#else
lv_font_t px_font_bold_1x = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 16,          /*The maximum line height required by the font*/
    .base_line = 3,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if PX_FONT_BOLD_1X*/

