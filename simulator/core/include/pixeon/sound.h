// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PX_SND_MESSAGE, PX_SND_DIRECT, PX_SND_INVITE, PX_SND_TURN, PX_SND_NEARBY,
    PX_SND_SENT, PX_SND_DELIVERED, PX_SND_FAILED, PX_SND_PIECE, PX_SND_WIN,
    PX_SND_LOSE, PX_SND_DRAW, PX_SND_DICE, PX_SND_TAP, PX_SND_HELLO, PX_SND_SLEEP,
    PX_SND_LOW, PX_SND_ERROR, PX_SND_MELLOW, PX_SND_SHORT, PX_SND_COO, PX_SND_KNOCK, PX_SND_TUNE, PX_SND_COUNT
} px_sound_id_t;
/* How loud. Medium is the plain level. Loud and Max push the sound past full scale and round off
 * the peaks, which a small buzzer turns into loudness. Kept settings hold these numbers. */
enum { PX_OFF, PX_QUIET, PX_MEDIUM, PX_LOUD, PX_MAX };
int px_sound_drive(int sample, int level);     /* a Medium-level sample at this level, within -511..511 */
/* Added to an id handed to the driver: a preview the user asked for, so it is not held back
 * by the gap kept between notifications. */
#define PX_SND_NOW 0x100
enum { PX_SOUND_RATE = 8000 };
typedef struct { uint8_t enabled, notifications, effects, tap; } px_sound_settings_t;
#define PX_SOUND_DEFAULTS {1, PX_LOUD, PX_LOUD, 0}
typedef struct {
    const char *name;
    bool notification, uninterrupted;
    uint16_t ms;
} px_sound_info_t;
typedef struct {
    int id, level;
    unsigned tick, segment, offset;
    uint32_t phase, random;
    int noise, volume, hz;
    bool active;
    uint8_t tune[32], tune_len, tune_tempo;   /* PX_SND_TUNE: the notes being sung, as in pixeon/card.h */
    uint16_t note_ms, note_hz;                /* the one in progress */
} px_voice_t;
typedef struct { int hz, duty, sample; } px_audio_t;  /* duty in 1024ths, signed sample in [-511,511] */
typedef struct { uint32_t last; bool announced; } px_sound_gate_t;
const px_sound_info_t *px_sound_info(int id);
int px_sound_find(const char *name);
int px_sound_level(const px_sound_settings_t *prefs, int id, bool viewer);
bool px_sound_allow(px_sound_gate_t *gate, int id, uint32_t now_ms);
bool px_voice_start(px_voice_t *v, int id, int level);
/* Sings a tune somebody composed: notes and tempo as a card carries them. Counts as an effect. */
bool px_voice_start_tune(px_voice_t *v, const uint8_t *notes, int count, int tempo, int level);
bool px_voice_next(px_voice_t *v, px_audio_t *out);
