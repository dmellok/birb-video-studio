/*******************************************************************************
 * Size: 14 px
 * Bpp: 1
 * Opts: --font third_party/atkinson/AtkinsonHyperlegible-Regular.ttf --size 14 --bpp 1 --format lvgl -r 0x20-0x7E -r 0xA0-0xFF -r 0x152-0x153 -r 0x2013-0x2014 -r 0x2018-0x201D -r 0x2026 -r 0x20AC --no-compress --lv-font-name px_font_text_1x -o ui/fonts/px_font_text_1x.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef PX_FONT_TEXT_1X
#define PX_FONT_TEXT_1X 1
#endif

#if PX_FONT_TEXT_1X

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xaa, 0xa3, 0xc0,

    /* U+0022 "\"" */
    0xb6, 0x80,

    /* U+0023 "#" */
    0x24, 0x24, 0xff, 0x24, 0x2c, 0x6c, 0xfe, 0x48,
    0x48,

    /* U+0024 "$" */
    0x10, 0x71, 0xf4, 0x89, 0xe, 0xf, 0x9, 0x13,
    0xa5, 0xf0, 0x80,

    /* U+0025 "%" */
    0x70, 0xc8, 0x88, 0x89, 0x8, 0xa0, 0x76, 0xe0,
    0x51, 0x9, 0x11, 0x11, 0x30, 0xe0,

    /* U+0026 "&" */
    0x38, 0x22, 0x11, 0x5, 0x5, 0xb4, 0x72, 0x19,
    0x8c, 0x79, 0x0,

    /* U+0027 "'" */
    0xe0,

    /* U+0028 "(" */
    0x4a, 0x49, 0x24, 0x48, 0x80,

    /* U+0029 ")" */
    0x48, 0x92, 0x49, 0x4a, 0x0,

    /* U+002A "*" */
    0x27, 0xc8, 0xa0,

    /* U+002B "+" */
    0x10, 0x20, 0x47, 0xf1, 0x2, 0x4, 0x0,

    /* U+002C "," */
    0xd8,

    /* U+002D "-" */
    0xf0,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0x8, 0x84, 0x62, 0x11, 0x8, 0xc0,

    /* U+0030 "0" */
    0x38, 0x8b, 0x8d, 0x19, 0x31, 0x63, 0xa2, 0x38,

    /* U+0031 "1" */
    0x3c, 0x92, 0x49, 0x20,

    /* U+0032 "2" */
    0x78, 0x88, 0x10, 0x20, 0x82, 0x8, 0x20, 0xfe,

    /* U+0033 "3" */
    0x7a, 0x10, 0x4e, 0xc, 0x18, 0x63, 0x78,

    /* U+0034 "4" */
    0x4, 0xc, 0x14, 0x24, 0x64, 0xc4, 0xff, 0x4,
    0x4,

    /* U+0035 "5" */
    0xfe, 0x8, 0x3e, 0x8c, 0x10, 0x63, 0x78,

    /* U+0036 "6" */
    0x3c, 0x8e, 0x5, 0xec, 0x70, 0x60, 0xa3, 0x3c,

    /* U+0037 "7" */
    0xfc, 0x10, 0x82, 0x10, 0x43, 0x8, 0x60,

    /* U+0038 "8" */
    0x38, 0x89, 0x13, 0xec, 0x70, 0x60, 0xe3, 0x7c,

    /* U+0039 "9" */
    0x39, 0x8a, 0xc, 0x1c, 0x67, 0x82, 0xc, 0x30,

    /* U+003A ":" */
    0xf0, 0x3c,

    /* U+003B ";" */
    0xf0, 0xd, 0x80,

    /* U+003C "<" */
    0x2, 0x39, 0xc6, 0x7, 0x3, 0x81, 0x80,

    /* U+003D "=" */
    0xfe, 0x0, 0x7, 0xf0,

    /* U+003E ">" */
    0x81, 0xc0, 0x60, 0x31, 0xcc, 0x20, 0x0,

    /* U+003F "?" */
    0x76, 0x42, 0x33, 0x10, 0x6, 0x30,

    /* U+0040 "@" */
    0x1e, 0x18, 0x65, 0xee, 0x89, 0xa2, 0x68, 0x95,
    0xf9, 0x80, 0x1e, 0x0,

    /* U+0041 "A" */
    0x18, 0xe, 0x5, 0x6, 0x82, 0x21, 0x11, 0xfc,
    0x82, 0xc1, 0x0,

    /* U+0042 "B" */
    0xfd, 0x6, 0xc, 0x1f, 0xd0, 0x60, 0xc1, 0xfc,

    /* U+0043 "C" */
    0x3c, 0x42, 0x80, 0x80, 0x80, 0x80, 0x80, 0x42,
    0x3c,

    /* U+0044 "D" */
    0xf9, 0xa, 0xc, 0x18, 0x30, 0x60, 0xc2, 0xf8,

    /* U+0045 "E" */
    0xfe, 0x8, 0x20, 0xfa, 0x8, 0x20, 0xfc,

    /* U+0046 "F" */
    0xfe, 0x8, 0x20, 0xfe, 0x8, 0x20, 0x80,

    /* U+0047 "G" */
    0x3c, 0x42, 0x80, 0x80, 0x8f, 0x81, 0x81, 0x43,
    0x3d,

    /* U+0048 "H" */
    0x83, 0x6, 0xc, 0x1f, 0xf0, 0x60, 0xc1, 0x82,

    /* U+0049 "I" */
    0xf4, 0x44, 0x44, 0x44, 0xf0,

    /* U+004A "J" */
    0x4, 0x10, 0x41, 0x4, 0x18, 0x73, 0x78,

    /* U+004B "K" */
    0x85, 0x12, 0x65, 0x8f, 0x1b, 0x22, 0x42, 0x86,

    /* U+004C "L" */
    0x82, 0x8, 0x20, 0x82, 0x8, 0x20, 0xfc,

    /* U+004D "M" */
    0xc1, 0xe0, 0xf8, 0xf4, 0x5a, 0x6c, 0xa6, 0x53,
    0x39, 0x88, 0x80,

    /* U+004E "N" */
    0xc3, 0x86, 0x8d, 0x99, 0x33, 0x62, 0xc3, 0x86,

    /* U+004F "O" */
    0x3e, 0x31, 0xb0, 0x70, 0x18, 0xc, 0x7, 0x6,
    0xc6, 0x3e, 0x0,

    /* U+0050 "P" */
    0xfd, 0x6, 0xc, 0x1f, 0xd0, 0x20, 0x40, 0x80,

    /* U+0051 "Q" */
    0x3e, 0x18, 0xcc, 0x1a, 0x2, 0x80, 0xa3, 0xac,
    0x39, 0x8e, 0x3e, 0xc0,

    /* U+0052 "R" */
    0xfd, 0x6, 0xc, 0x1f, 0xd3, 0x23, 0x42, 0x82,

    /* U+0053 "S" */
    0x7d, 0x8e, 0x6, 0x3, 0xc0, 0xc0, 0xe3, 0x7c,

    /* U+0054 "T" */
    0xff, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10,

    /* U+0055 "U" */
    0x83, 0x6, 0xc, 0x18, 0x30, 0x60, 0xe3, 0x7c,

    /* U+0056 "V" */
    0xc3, 0x43, 0x42, 0x66, 0x26, 0x24, 0x3c, 0x18,
    0x18,

    /* U+0057 "W" */
    0xc6, 0x34, 0x62, 0x46, 0x24, 0xa6, 0x69, 0x42,
    0x94, 0x29, 0x43, 0x1c, 0x30, 0x80,

    /* U+0058 "X" */
    0x43, 0x31, 0xd, 0x83, 0x81, 0x80, 0xe0, 0xd8,
    0xc4, 0x41, 0x0,

    /* U+0059 "Y" */
    0x82, 0x89, 0x11, 0x43, 0x82, 0x4, 0x8, 0x10,

    /* U+005A "Z" */
    0xfe, 0xc, 0x30, 0x41, 0x6, 0x18, 0x60, 0xfe,

    /* U+005B "[" */
    0xf2, 0x49, 0x24, 0x93, 0x80,

    /* U+005C "\\" */
    0xc2, 0x10, 0x42, 0x18, 0x42, 0x8,

    /* U+005D "]" */
    0xe4, 0x92, 0x49, 0x27, 0x80,

    /* U+005E "^" */
    0x30, 0xc5, 0x92, 0x8c,

    /* U+005F "_" */
    0xf8,

    /* U+0060 "`" */
    0xb0,

    /* U+0061 "a" */
    0x7b, 0x10, 0x5f, 0x86, 0x37, 0x40,

    /* U+0062 "b" */
    0x82, 0xb, 0xb3, 0x86, 0x18, 0x73, 0xb8,

    /* U+0063 "c" */
    0x79, 0x38, 0x20, 0x83, 0x37, 0x80,

    /* U+0064 "d" */
    0x4, 0x17, 0x73, 0x86, 0x18, 0x73, 0x74,

    /* U+0065 "e" */
    0x79, 0x38, 0x7f, 0x81, 0x7, 0x80,

    /* U+0066 "f" */
    0xd, 0x74, 0x92, 0x48,

    /* U+0067 "g" */
    0x77, 0x38, 0x61, 0x87, 0x37, 0x41, 0x4d, 0xe0,

    /* U+0068 "h" */
    0x82, 0xb, 0xb1, 0x86, 0x18, 0x61, 0x84,

    /* U+0069 "i" */
    0xc, 0x64, 0x92, 0x48,

    /* U+006A "j" */
    0x3, 0x2, 0x22, 0x22, 0x22, 0x2e,

    /* U+006B "k" */
    0x82, 0x9, 0xac, 0xa3, 0x8b, 0x24, 0x88,

    /* U+006C "l" */
    0xaa, 0xaa, 0xc0,

    /* U+006D "m" */
    0xb7, 0x66, 0x62, 0x31, 0x18, 0x8c, 0x46, 0x22,

    /* U+006E "n" */
    0xbb, 0x18, 0x61, 0x86, 0x18, 0x40,

    /* U+006F "o" */
    0x38, 0x8a, 0xc, 0x18, 0x28, 0x8e, 0x0,

    /* U+0070 "p" */
    0xbb, 0x38, 0x61, 0x87, 0x3b, 0xa0, 0x80,

    /* U+0071 "q" */
    0x74, 0x66, 0x21, 0x10, 0x88, 0x46, 0x61, 0xd0,
    0x8, 0x3, 0x80,

    /* U+0072 "r" */
    0xbc, 0x88, 0x88, 0x80,

    /* U+0073 "s" */
    0x7a, 0x28, 0x1e, 0x6, 0x17, 0x80,

    /* U+0074 "t" */
    0x44, 0xf4, 0x44, 0x44, 0x70,

    /* U+0075 "u" */
    0x8c, 0x63, 0x18, 0xcd, 0xa0,

    /* U+0076 "v" */
    0x85, 0x34, 0x92, 0x38, 0xc3, 0x0,

    /* U+0077 "w" */
    0x88, 0xe6, 0xd5, 0x4a, 0xa5, 0x51, 0x18, 0x88,

    /* U+0078 "x" */
    0xc5, 0xa3, 0x8c, 0x39, 0x2c, 0x40,

    /* U+0079 "y" */
    0x45, 0x16, 0xca, 0x28, 0xe1, 0x4, 0x60,

    /* U+007A "z" */
    0xf8, 0xc4, 0x44, 0x63, 0xe0,

    /* U+007B "{" */
    0x69, 0x25, 0x12, 0x49, 0x80,

    /* U+007C "|" */
    0xff, 0xe0,

    /* U+007D "}" */
    0xc9, 0x24, 0x52, 0x4b, 0x0,

    /* U+007E "~" */
    0xe6, 0x70,

    /* U+00A0 " " */
    0x0,

    /* U+00A1 "¡" */
    0xf2, 0xaa, 0x80,

    /* U+00A2 "¢" */
    0x10, 0x79, 0x54, 0x89, 0x12, 0x15, 0x9e, 0x10,

    /* U+00A3 "£" */
    0x3c, 0x89, 0x2, 0xf, 0x84, 0x8, 0x38, 0xc,

    /* U+00A4 "¤" */
    0xff, 0x38, 0x61, 0xcf, 0xf0,

    /* U+00A5 "¥" */
    0x82, 0x89, 0xb1, 0x41, 0xf, 0x84, 0x3e, 0x10,

    /* U+00A6 "¦" */
    0xf1, 0xe0,

    /* U+00A7 "§" */
    0x39, 0x14, 0x1c, 0x8e, 0x14, 0x4e, 0x5, 0x13,
    0x80,

    /* U+00A8 "¨" */
    0x90,

    /* U+00A9 "©" */
    0x1e, 0x18, 0x65, 0xca, 0x89, 0xa0, 0x68, 0x1a,
    0x5, 0x72, 0x61, 0x87, 0x80,

    /* U+00AA "ª" */
    0x62, 0xdf,

    /* U+00AB "«" */
    0x6d, 0x29, 0x24, 0x49, 0xb0,

    /* U+00AC "¬" */
    0xfe, 0x4, 0x8, 0x10,

    /* U+00AD "­" */
    0xf0,

    /* U+00AE "®" */
    0x1e, 0x18, 0x65, 0xca, 0x49, 0x92, 0x67, 0x19,
    0x45, 0x4a, 0x61, 0x87, 0x80,

    /* U+00AF "¯" */
    0xf0,

    /* U+00B0 "°" */
    0x69, 0x96,

    /* U+00B1 "±" */
    0x10, 0x23, 0xf8, 0x81, 0x0, 0x3f, 0x80,

    /* U+00B2 "²" */
    0x71, 0x24, 0xf0,

    /* U+00B3 "³" */
    0x71, 0x21, 0x70,

    /* U+00B4 "´" */
    0x60,

    /* U+00B5 "µ" */
    0x8a, 0x28, 0xa2, 0x8a, 0x6f, 0xe0, 0x80,

    /* U+00B6 "¶" */
    0x7f, 0xcb, 0x97, 0x26, 0x44, 0x89, 0x12, 0x24,
    0x48, 0x90,

    /* U+00B7 "·" */
    0xf0,

    /* U+00B8 "¸" */
    0x4f, 0x80,

    /* U+00B9 "¹" */
    0xd5, 0x40,

    /* U+00BA "º" */
    0x69, 0x96,

    /* U+00BB "»" */
    0x91, 0x26, 0xdb, 0x4a, 0x40,

    /* U+00BC "¼" */
    0xc1, 0x10, 0x84, 0x61, 0x10, 0x48, 0x86, 0x63,
    0x28, 0x9f, 0x40, 0x80,

    /* U+00BD "½" */
    0xc1, 0x10, 0xc4, 0x21, 0x10, 0x49, 0xc6, 0x11,
    0x8, 0x84, 0x43, 0xc0,

    /* U+00BE "¾" */
    0x60, 0x92, 0x20, 0x44, 0x31, 0x1, 0x41, 0xe8,
    0x82, 0x30, 0x8a, 0x13, 0xe4, 0x8,

    /* U+00BF "¿" */
    0x30, 0xc0, 0x4, 0x31, 0x8, 0x23, 0x78,

    /* U+00C0 "À" */
    0x10, 0x4, 0x0, 0x3, 0x1, 0xc0, 0xa0, 0xd0,
    0x44, 0x22, 0x3f, 0x90, 0x58, 0x20,

    /* U+00C1 "Á" */
    0x4, 0x4, 0x0, 0x3, 0x1, 0xc0, 0xa0, 0xd0,
    0x44, 0x22, 0x3f, 0x90, 0x58, 0x20,

    /* U+00C2 "Â" */
    0x18, 0x13, 0x0, 0x3, 0x1, 0xc0, 0xa0, 0xd0,
    0x44, 0x22, 0x3f, 0x90, 0x58, 0x20,

    /* U+00C3 "Ã" */
    0x1a, 0x16, 0x0, 0x3, 0x1, 0xc0, 0xa0, 0xd0,
    0x44, 0x22, 0x3f, 0x90, 0x58, 0x20,

    /* U+00C4 "Ä" */
    0x24, 0x0, 0x0, 0x18, 0x3c, 0x3c, 0x24, 0x66,
    0x66, 0x7e, 0xc3, 0xc3,

    /* U+00C5 "Å" */
    0x8, 0xa, 0x5, 0x1, 0x1, 0xc0, 0xa0, 0x50,
    0x44, 0x22, 0x3f, 0x90, 0x58, 0x30,

    /* U+00C6 "Æ" */
    0x3, 0xfc, 0xc, 0x0, 0x50, 0x3, 0x40, 0x19,
    0xf0, 0x44, 0x3, 0xf0, 0x18, 0x40, 0xc1, 0xfc,

    /* U+00C7 "Ç" */
    0x3c, 0x43, 0x80, 0x80, 0x80, 0x80, 0x80, 0x43,
    0x3c, 0x18, 0x18,

    /* U+00C8 "È" */
    0x40, 0xc0, 0x3f, 0x82, 0x8, 0x3e, 0x82, 0x8,
    0x3f,

    /* U+00C9 "É" */
    0x10, 0x80, 0x3f, 0x82, 0x8, 0x3e, 0x82, 0x8,
    0x3f,

    /* U+00CA "Ê" */
    0x31, 0x20, 0x3f, 0x82, 0x8, 0x3e, 0x82, 0x8,
    0x3f,

    /* U+00CB "Ë" */
    0x48, 0x0, 0x3f, 0x82, 0x8, 0x3e, 0x82, 0x8,
    0x3f,

    /* U+00CC "Ì" */
    0x84, 0xf, 0x44, 0x44, 0x44, 0x4f,

    /* U+00CD "Í" */
    0x24, 0xf, 0x44, 0x44, 0x44, 0x4f,

    /* U+00CE "Î" */
    0x6b, 0xf, 0x44, 0x44, 0x44, 0x4f,

    /* U+00CF "Ï" */
    0x90, 0xf, 0x22, 0x22, 0x22, 0x2f,

    /* U+00D0 "Ð" */
    0x7e, 0x21, 0x90, 0x28, 0x1f, 0x8a, 0x5, 0x2,
    0x86, 0x7e, 0x0,

    /* U+00D1 "Ñ" */
    0x34, 0x98, 0x6, 0x1c, 0x34, 0x6c, 0xc9, 0x9b,
    0x16, 0x1c, 0x30,

    /* U+00D2 "Ò" */
    0x10, 0x4, 0x0, 0x7, 0xc6, 0x36, 0xe, 0x3,
    0x1, 0x80, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D3 "Ó" */
    0x4, 0x4, 0x0, 0x7, 0xc6, 0x36, 0xe, 0x3,
    0x1, 0x80, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D4 "Ô" */
    0x1c, 0x11, 0x0, 0x7, 0xc6, 0x36, 0xe, 0x3,
    0x1, 0x80, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D5 "Õ" */
    0x32, 0x16, 0x0, 0x7, 0xc6, 0x36, 0xe, 0x3,
    0x1, 0x80, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D6 "Ö" */
    0x24, 0x0, 0x0, 0x7, 0xc6, 0x36, 0xe, 0x3,
    0x1, 0x80, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+00D7 "×" */
    0x8d, 0x63, 0x1c, 0xcc,

    /* U+00D8 "Ø" */
    0x3e, 0xb1, 0xb0, 0xf0, 0x98, 0x8c, 0x86, 0x86,
    0xc6, 0xbe, 0x0,

    /* U+00D9 "Ù" */
    0x20, 0x20, 0x4, 0x18, 0x30, 0x60, 0xc1, 0x83,
    0x7, 0x1b, 0xe0,

    /* U+00DA "Ú" */
    0x8, 0x20, 0x4, 0x18, 0x30, 0x60, 0xc1, 0x83,
    0x7, 0x1b, 0xe0,

    /* U+00DB "Û" */
    0x38, 0xd8, 0x4, 0x18, 0x30, 0x60, 0xc1, 0x83,
    0x7, 0x1b, 0xe0,

    /* U+00DC "Ü" */
    0x24, 0x0, 0x4, 0x18, 0x30, 0x60, 0xc1, 0x83,
    0x7, 0x1b, 0xe0,

    /* U+00DD "Ý" */
    0x8, 0x20, 0x4, 0x14, 0x48, 0x8a, 0x1c, 0x10,
    0x20, 0x40, 0x80,

    /* U+00DE "Þ" */
    0x82, 0xf, 0xa1, 0x86, 0x1f, 0xa0, 0x80,

    /* U+00DF "ß" */
    0x79, 0x8a, 0x14, 0xc8, 0x70, 0x60, 0xc3, 0x98,

    /* U+00E0 "à" */
    0x0, 0x80, 0x1e, 0xc4, 0x17, 0xe1, 0x8d, 0xd0,

    /* U+00E1 "á" */
    0x0, 0x60, 0x1e, 0xc4, 0x17, 0xe1, 0x8d, 0xd0,

    /* U+00E2 "â" */
    0x31, 0x27, 0xb1, 0x5, 0xf8, 0x63, 0x74,

    /* U+00E3 "ã" */
    0x78, 0x7, 0xb1, 0x5, 0xf8, 0x63, 0x74,

    /* U+00E4 "ä" */
    0x48, 0x7, 0x91, 0x5, 0xf8, 0x63, 0x74,

    /* U+00E5 "å" */
    0x38, 0xa3, 0x80, 0x7b, 0x10, 0x5f, 0x86, 0x37,
    0x40,

    /* U+00E6 "æ" */
    0x7b, 0xd8, 0xcc, 0x10, 0xbf, 0xf8, 0x41, 0x1c,
    0x1e, 0xf0,

    /* U+00E7 "ç" */
    0x39, 0x38, 0x20, 0x81, 0x37, 0x8c, 0x30,

    /* U+00E8 "è" */
    0x0, 0x80, 0x1e, 0x4e, 0x1f, 0xe0, 0x41, 0xe0,

    /* U+00E9 "é" */
    0x0, 0x40, 0x1e, 0x4e, 0x1f, 0xe0, 0x41, 0xe0,

    /* U+00EA "ê" */
    0x30, 0x27, 0x93, 0x87, 0xf8, 0x10, 0x78,

    /* U+00EB "ë" */
    0x48, 0x7, 0xb2, 0x87, 0xf8, 0x32, 0x78,

    /* U+00EC "ì" */
    0x23, 0x55, 0x50,

    /* U+00ED "í" */
    0x8, 0x64, 0x92, 0x48,

    /* U+00EE "î" */
    0x61, 0x62, 0x22, 0x22, 0x20,

    /* U+00EF "ï" */
    0x90, 0x62, 0x22, 0x22, 0x20,

    /* U+00F0 "ð" */
    0x3c, 0x18, 0x4b, 0xdc, 0x70, 0x60, 0xe2, 0x38,

    /* U+00F1 "ñ" */
    0x78, 0xb, 0xb1, 0x86, 0x18, 0x61, 0x84,

    /* U+00F2 "ò" */
    0x0, 0x60, 0x1, 0xc4, 0x50, 0x60, 0xc1, 0x44,
    0x70,

    /* U+00F3 "ó" */
    0x0, 0x30, 0x1, 0xc4, 0x50, 0x60, 0xc1, 0x44,
    0x70,

    /* U+00F4 "ô" */
    0x38, 0x0, 0xe2, 0x28, 0x30, 0x60, 0xa2, 0x38,

    /* U+00F5 "õ" */
    0x78, 0x0, 0xe2, 0x28, 0x30, 0x60, 0xa2, 0x38,

    /* U+00F6 "ö" */
    0x48, 0x0, 0xe2, 0x28, 0x30, 0x60, 0xa2, 0x38,

    /* U+00F7 "÷" */
    0x30, 0x60, 0x7, 0xf0, 0x6, 0xc, 0x0,

    /* U+00F8 "ø" */
    0x3e, 0x8e, 0x2c, 0x9a, 0x38, 0xbe, 0x0,

    /* U+00F9 "ù" */
    0x3, 0x1, 0x18, 0xc6, 0x31, 0x9b, 0x40,

    /* U+00FA "ú" */
    0x11, 0x81, 0x18, 0xc6, 0x31, 0x9b, 0x40,

    /* U+00FB "û" */
    0x70, 0x23, 0x18, 0xc6, 0x33, 0x68,

    /* U+00FC "ü" */
    0x48, 0x23, 0x18, 0xc6, 0x33, 0x68,

    /* U+00FD "ý" */
    0x0, 0x60, 0x11, 0x45, 0xb2, 0x8a, 0x38, 0x41,
    0x18,

    /* U+00FE "þ" */
    0x82, 0xb, 0xb3, 0x86, 0x18, 0x73, 0xba, 0x8,
    0x0,

    /* U+00FF "ÿ" */
    0x48, 0x8, 0xf2, 0x49, 0x67, 0xc, 0x30, 0x8e,
    0x0,

    /* U+0152 "Œ" */
    0x3d, 0xfa, 0x18, 0x20, 0x41, 0x2, 0x8, 0x1f,
    0x40, 0x82, 0x4, 0x8, 0x60, 0x3d, 0xf8,

    /* U+0153 "œ" */
    0x3d, 0xe4, 0x73, 0x82, 0x18, 0x3f, 0x82, 0x4,
    0x70, 0x3d, 0xe0,

    /* U+2013 "–" */
    0xfc,

    /* U+2014 "—" */
    0xff, 0xc0,

    /* U+2018 "‘" */
    0x6c,

    /* U+2019 "’" */
    0xd8,

    /* U+201A "‚" */
    0xd8,

    /* U+201C "“" */
    0x54, 0xb4,

    /* U+201D "”" */
    0xd5, 0x90,

    /* U+2026 "…" */
    0xdb, 0xdb,

    /* U+20AC "€" */
    0x1e, 0x23, 0x40, 0xf8, 0x40, 0xf0, 0x40, 0x23,
    0x1e
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 63, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 63, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 67, .box_w = 3, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 6, .adv_w = 147, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 15, .adv_w = 133, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 26, .adv_w = 208, .box_w = 12, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 40, .adv_w = 158, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 51, .adv_w = 36, .box_w = 1, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 52, .adv_w = 67, .box_w = 3, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 57, .adv_w = 67, .box_w = 3, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 62, .adv_w = 97, .box_w = 5, .box_h = 4, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 65, .adv_w = 135, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 72, .adv_w = 46, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 73, .adv_w = 82, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 74, .adv_w = 46, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 75, .adv_w = 84, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 81, .adv_w = 145, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 89, .adv_w = 90, .box_w = 3, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 93, .adv_w = 123, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 101, .adv_w = 129, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 108, .adv_w = 138, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 117, .adv_w = 131, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 124, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 132, .adv_w = 114, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 139, .adv_w = 138, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 147, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 155, .adv_w = 46, .box_w = 2, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 157, .adv_w = 46, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 160, .adv_w = 124, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 167, .adv_w = 135, .box_w = 7, .box_h = 4, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 171, .adv_w = 124, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 178, .adv_w = 116, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 184, .adv_w = 175, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 196, .adv_w = 140, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 207, .adv_w = 139, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 215, .adv_w = 147, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 224, .adv_w = 151, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 232, .adv_w = 127, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 239, .adv_w = 123, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 159, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 255, .adv_w = 155, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 263, .adv_w = 93, .box_w = 4, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 268, .adv_w = 114, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 275, .adv_w = 140, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 283, .adv_w = 121, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 290, .adv_w = 184, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 301, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 309, .adv_w = 163, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 320, .adv_w = 135, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 328, .adv_w = 169, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 340, .adv_w = 138, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 348, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 356, .adv_w = 125, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 365, .adv_w = 155, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 373, .adv_w = 132, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 382, .adv_w = 188, .box_w = 12, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 396, .adv_w = 140, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 407, .adv_w = 133, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 415, .adv_w = 136, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 423, .adv_w = 71, .box_w = 3, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 428, .adv_w = 84, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 434, .adv_w = 71, .box_w = 3, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 439, .adv_w = 124, .box_w = 6, .box_h = 5, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 443, .adv_w = 89, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 444, .adv_w = 60, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 445, .adv_w = 118, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 451, .adv_w = 127, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 458, .adv_w = 112, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 464, .adv_w = 126, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 471, .adv_w = 121, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 477, .adv_w = 70, .box_w = 3, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 481, .adv_w = 125, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 489, .adv_w = 122, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 496, .adv_w = 62, .box_w = 3, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 500, .adv_w = 57, .box_w = 4, .box_h = 12, .ofs_x = -1, .ofs_y = -2},
    {.bitmap_index = 506, .adv_w = 110, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 513, .adv_w = 54, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 516, .adv_w = 188, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 524, .adv_w = 122, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 530, .adv_w = 124, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 537, .adv_w = 127, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 544, .adv_w = 129, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 555, .adv_w = 76, .box_w = 4, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 559, .adv_w = 106, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 565, .adv_w = 73, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 570, .adv_w = 120, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 575, .adv_w = 99, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 581, .adv_w = 146, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 589, .adv_w = 103, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 595, .adv_w = 96, .box_w = 6, .box_h = 9, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 602, .adv_w = 103, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 607, .adv_w = 71, .box_w = 3, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 612, .adv_w = 52, .box_w = 1, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 614, .adv_w = 71, .box_w = 3, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 619, .adv_w = 124, .box_w = 6, .box_h = 2, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 621, .adv_w = 63, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 622, .adv_w = 63, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 625, .adv_w = 112, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 633, .adv_w = 131, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 641, .adv_w = 130, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 646, .adv_w = 133, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 654, .adv_w = 52, .box_w = 1, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 656, .adv_w = 119, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 665, .adv_w = 95, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 666, .adv_w = 179, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 679, .adv_w = 83, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 681, .adv_w = 126, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 686, .adv_w = 135, .box_w = 7, .box_h = 4, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 690, .adv_w = 78, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 691, .adv_w = 179, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 704, .adv_w = 86, .box_w = 4, .box_h = 1, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 705, .adv_w = 79, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 707, .adv_w = 130, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 714, .adv_w = 86, .box_w = 4, .box_h = 5, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 717, .adv_w = 86, .box_w = 4, .box_h = 5, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 720, .adv_w = 60, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 721, .adv_w = 124, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 728, .adv_w = 114, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 738, .adv_w = 53, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 739, .adv_w = 65, .box_w = 3, .box_h = 3, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 741, .adv_w = 57, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 743, .adv_w = 85, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 745, .adv_w = 126, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 750, .adv_w = 185, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 762, .adv_w = 182, .box_w = 10, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 774, .adv_w = 194, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 788, .adv_w = 116, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 795, .adv_w = 140, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 809, .adv_w = 140, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 823, .adv_w = 140, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 837, .adv_w = 140, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 851, .adv_w = 140, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 863, .adv_w = 140, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 877, .adv_w = 224, .box_w = 14, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 893, .adv_w = 147, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 904, .adv_w = 127, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 913, .adv_w = 127, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 922, .adv_w = 127, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 931, .adv_w = 127, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 940, .adv_w = 93, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 946, .adv_w = 93, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 952, .adv_w = 93, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 958, .adv_w = 93, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 964, .adv_w = 159, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 975, .adv_w = 154, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 986, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1000, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1014, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1028, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1042, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1056, .adv_w = 118, .box_w = 6, .box_h = 5, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 1060, .adv_w = 163, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1071, .adv_w = 155, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1082, .adv_w = 155, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1093, .adv_w = 155, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1104, .adv_w = 155, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1115, .adv_w = 133, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1126, .adv_w = 129, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1133, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1141, .adv_w = 118, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1149, .adv_w = 118, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1157, .adv_w = 118, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1164, .adv_w = 118, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1171, .adv_w = 118, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1178, .adv_w = 118, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1187, .adv_w = 196, .box_w = 11, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1197, .adv_w = 112, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1204, .adv_w = 121, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1212, .adv_w = 121, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1220, .adv_w = 121, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1227, .adv_w = 121, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1234, .adv_w = 62, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1237, .adv_w = 62, .box_w = 3, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1241, .adv_w = 62, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1246, .adv_w = 62, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1251, .adv_w = 127, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1259, .adv_w = 122, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1266, .adv_w = 124, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1275, .adv_w = 124, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1284, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1292, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1300, .adv_w = 124, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1308, .adv_w = 135, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1315, .adv_w = 124, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1322, .adv_w = 120, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1329, .adv_w = 120, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1336, .adv_w = 120, .box_w = 5, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1342, .adv_w = 120, .box_w = 5, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1348, .adv_w = 96, .box_w = 6, .box_h = 12, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1357, .adv_w = 127, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1366, .adv_w = 96, .box_w = 6, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1375, .adv_w = 236, .box_w = 13, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1390, .adv_w = 208, .box_w = 12, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1401, .adv_w = 108, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1402, .adv_w = 179, .box_w = 10, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1404, .adv_w = 53, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 1405, .adv_w = 53, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 1406, .adv_w = 53, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1407, .adv_w = 89, .box_w = 5, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 1409, .adv_w = 89, .box_w = 4, .box_h = 3, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 1411, .adv_w = 156, .box_w = 8, .box_h = 2, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1413, .adv_w = 149, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0}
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
    4, 5, 6, 7, 0, 8, 9, 10,
    11, 12, 13, 0, 0, 0, 0, 0,
    0, 0, 14, 15, 16, 17, 18, 19,
    20, 0, 21, 22, 23, 24, 0, 0,
    17, 25, 26, 27, 28, 29, 22, 30,
    31, 32, 33, 34, 0, 0, 0, 0,
    0, 0, 0, 0, 35, 0, 36, 37,
    38, 39, 0, 40, 41, 42, 39, 39,
    0, 0, 43, 44, 45, 46, 47, 48,
    49, 50, 48, 51, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    14, 14, 14, 14, 14, 14, 18, 16,
    18, 18, 18, 18, 21, 21, 21, 21,
    17, 0, 17, 17, 17, 17, 17, 0,
    0, 22, 22, 22, 22, 33, 0, 0,
    39, 39, 39, 39, 39, 39, 36, 35,
    36, 36, 36, 36, 0, 0, 0, 0,
    17, 39, 0, 0, 0, 0, 0, 0,
    0, 47, 47, 47, 47, 48, 0, 48,
    18, 36, 3, 3, 0, 52, 2, 0,
    52, 2, 0
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 2, 0, 0, 3, 4, 3,
    5, 0, 6, 7, 0, 8, 9, 0,
    10, 11, 12, 0, 0, 0, 0, 0,
    0, 0, 13, 0, 14, 0, 0, 0,
    14, 0, 15, 16, 0, 0, 0, 0,
    14, 0, 14, 0, 0, 17, 18, 19,
    20, 21, 22, 23, 0, 0, 0, 0,
    0, 0, 24, 0, 25, 25, 25, 26,
    27, 0, 28, 29, 0, 30, 31, 31,
    25, 32, 25, 33, 34, 35, 36, 37,
    38, 39, 37, 40, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    41, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    13, 13, 13, 13, 13, 13, 42, 14,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 14, 14, 14, 14, 14, 0,
    0, 0, 0, 0, 0, 22, 0, 0,
    24, 24, 24, 24, 24, 24, 24, 25,
    25, 25, 25, 25, 28, 28, 28, 28,
    25, 31, 25, 25, 25, 25, 25, 0,
    25, 36, 36, 36, 36, 37, 0, 37,
    14, 25, 4, 4, 0, 0, 3, 0,
    0, 3, 0
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 7, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -11, -7, 7, 0, -12, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -21, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -17, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -5,
    -4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 7, 0, 0, -12,
    0, 6, 0, -11, 0, 8, -11, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -7, 0,
    0, 0, 0, -6, 0, 0, 0, -4,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -6, 0,
    0, 0, 0, 0, 0, 0, 0, -5,
    0, -4, -5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 4, -8,
    0, 0, -15, -6, -15, -11, 0, -15,
    0, 0, 0, 0, 0, 0, 0, -5,
    0, 0, 0, 0, -6, -5, -9, -10,
    4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -4, 0, 0, 0, 0, 0, -4, 0,
    -4, -6, 0, -3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -9, 0, -6, 0,
    -9, 0, -6, -4, -4, -11, -4, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -4,
    0, -16, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -4,
    0, 0, 0, 0, 4, 4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -9, 0, 0, -7, 5, 0, 0, 0,
    0, 0, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -26, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -4, 0,
    -6, 0, 0, -11, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -6, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -6, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -11, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -10,
    -11, -11, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, -8, 0, 6, -23, -5,
    -15, -9, 6, -19, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, -9, -11, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -18, 0, 0, -15,
    0, 0, 0, 0, -6, -4, -4, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 6, 0,
    0, 0, 0, 0, 0, 0, 4, -9,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    4, -5, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, -4,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -15, -9, 0, -23,
    5, 0, 9, 6, 0, 4, 0, -13,
    -19, 4, -15, 0, 0, 0, -15, -13,
    -13, -9, 0, -13, 0, 0, 0, 0,
    0, -28, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -15, -6,
    0, -9, 9, 0, 4, 4, 0, 4,
    0, -9, -11, 0, -11, 0, 0, 0,
    -4, 0, 0, -4, 0, 0, 0, 0,
    0, 0, 0, -21, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -11, -4, 0, -6, 6, 0, 4, 0,
    0, 0, 0, -6, -5, 0, -6, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    -4, 0, 0, 0, 0, 0, 0, 0,
    0, -6, -4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -15, -11, 0, -13,
    4, 0, 4, 0, 0, 0, 0, -17,
    -19, 0, -19, 0, 0, 0, 0, 0,
    0, -13, 0, -9, 0, 0, -4, -4,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -6, 0, 0, 0,
    0, 0, 0, 0, -6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -11, 0, 0, -6,
    0, -17, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -15, 0,
    -9, -6, -4, -17, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 4, 0, 0, 0, -7,
    -5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -11,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -13, 0, 0, -6,
    0, -15, 0, 0, -2, 0, -3, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 6, -4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 4, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    0, 5, 0, 0, 0, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -11, 0, 0, 0,
    0, -6, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 6, 0, 0, 0, -3, 0, 4,
    0, 0, 0, 0, 0, 0, 0, 0,
    4, 0, 6, 5, 5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 5,
    -9, 0, -4, 0, 0, -13, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 5, 0,
    0, 0, 0, 0, 0, 0, 0, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -16, 0, 0, 0,
    0, -9, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -13, 0, 0, 0, 0, 0,
    0, 0, -4, 0, -4, -4, 0, 5,
    0, 0, 0, 0, 0, 0, 0, 5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 4, 0,
    0, 0, 0, 0, 0, 0, 0, -4,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -6,
    0, 0, 0, 0, 0, 0, 0, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 52,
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
const lv_font_t px_font_text_1x = {
#else
lv_font_t px_font_text_1x = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 15,          /*The maximum line height required by the font*/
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



#endif /*#if PX_FONT_TEXT_1X*/

