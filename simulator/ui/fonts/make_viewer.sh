#!/bin/sh
# From the project root with lv_font_conv 1.5.3 on PATH. The viewer's large reading fonts;
# lv_conf.h leaves them out of boards that are not viewers.
set -eu
for face in Regular Bold; do
    case $face in
        Regular) name=px_viewer_regular; size=32 ;;
        Bold) name=px_viewer_bold; size=30 ;;
    esac
    lv_font_conv --font "third_party/atkinson/AtkinsonHyperlegible-$face.ttf" --size "$size" --bpp 1 \
        --format lvgl -r 0x20-0x7E -r 0xA0-0xFF -r 0x152-0x153 -r 0x2013-0x2014 -r 0x2018-0x201D -r 0x2026 -r 0x20AC \
        --no-compress --lv-font-name "$name" -o "ui/fonts/$name.c"
done
