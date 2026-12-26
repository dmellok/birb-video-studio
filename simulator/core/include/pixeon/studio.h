// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include <stdbool.h>
#include <stdint.h>

enum { PX_TRACKS=4, PX_DRUMS=3, PX_STEPS=32, PX_VOICES=8, PX_SCALES=4 };
enum { PX_KEYS, PX_PLUCK, PX_BELL, PX_FLUTE, PX_BASS, PX_CHIP, PX_MARIMBA, PX_PIGEON };
/* Studio v1. All fields are single bytes. Each track holds 32 cells, even
 * steps in the low nibble. 0 = rest, 1..8 = scale degree, drums use 4 bits. */
typedef struct { uint8_t instrument, level, octave, gate, cells[16]; } px_track_t;
typedef struct {
    uint8_t bpm, key, scale, steps, swing;
    px_track_t tracks[PX_TRACKS];
} px_song_t;
_Static_assert(sizeof(px_song_t)==85, "studio v1 payload");
static inline int px_cell(const px_track_t *t,int i)
{
    return (t->cells[i/2] >> (4*(i&1))) & 15;
}
static inline void px_put_cell(px_track_t *t,int i,int note)
{
    int shift=4*(i&1);
    t->cells[i/2]=(t->cells[i/2]&~(15<<shift)) | ((note&15)<<shift);
}
static inline bool px_song_valid(const px_song_t *s)
{
    if (!s || s->bpm<60 || s->bpm>180 || s->steps<8 || s->steps>32 || s->steps%8 ||
        s->key>11 || s->scale>=PX_SCALES || s->swing>2) return false;
    for (int i=0;i<PX_TRACKS;i++) {
        const px_track_t *t=s->tracks+i;
        if (t->instrument>=(i==PX_DRUMS?3:PX_VOICES) || t->octave>2 || t->level>4 || t->gate>2) return false;
        if (i!=PX_DRUMS) for (int j=0;j<16;j++)
            if ((t->cells[j]&15)>8 || (t->cells[j]>>4)>8) return false;
    }
    return true;
}
typedef struct {
    px_song_t song;
    struct { unsigned phase, delta, age, length, release; } part[3];
    unsigned sample, next, random, drum_age[4], kick_phase;
    int step, level;
    bool loop;
} px_mix_t;
void px_song_make(px_song_t *s,int style,unsigned seed);
void px_song_vary(px_song_t *s,int track,unsigned seed);
int px_song_pitch(const px_song_t *s,int degree); /* semitones above C */
int px_song_fallback(const px_song_t *s,uint8_t *notes,int *tempo);
bool px_mix_start(px_mix_t *m,const px_song_t *s,int level,bool loop);
bool px_mix_live(px_mix_t *m,const px_song_t *s);
bool px_mix_next(px_mix_t *m,int *sample);
