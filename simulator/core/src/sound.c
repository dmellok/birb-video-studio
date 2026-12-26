// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "pixeon/sound.h"
#include <string.h>
#include "pixeon/card.h"

enum { COO, PURR, WING, PECK, REST, HOOT };
typedef struct { uint16_t ms, from, crest, to; uint8_t gain, kind; } note_t;
typedef struct { px_sound_info_t info; note_t notes[12]; } phrase_t;
#define C(ms,a,b,c,g) {ms,a,b,c,g,COO}
#define H(ms,a,b,c,g) {ms,a,b,c,g,HOOT}
#define P(ms,a,b,c,g) {ms,a,b,c,g,PURR}
#define F(ms,h,g) {ms,h,h,h/2,g,WING}
#define T(ms,h,g) {ms,h,h/2,h/3,g,PECK}
#define R(ms) {ms,0,0,0,0,REST}
#define ALERT(n,t) {n,true,false,t}
#define EFFECT(n,t) {n,false,false,t}
// Milliseconds, start/crest/release in Hz and gain in hundredths.
static const phrase_t phrases[PX_SND_COUNT] = {
    [PX_SND_MESSAGE] = {ALERT("message",740), {C(135,640,680,570,67),R(35),C(350,650,830,685,100),R(35),C(185,640,680,510,64)}},
    [PX_SND_DIRECT] = {ALERT("message-direct",875), {C(150,545,620,480,68),R(40),C(365,570,740,640,98),R(35),C(170,585,620,490,68),R(15),P(100,510,550,470,44)}},
    [PX_SND_INVITE] = {ALERT("invite",480), {C(165,570,660,550,76),R(55),C(260,670,850,985,95)}},
    [PX_SND_TURN] = {ALERT("your-turn",270), {C(100,650,740,610,82),R(30),C(140,730,880,805,87)}},
    [PX_SND_NEARBY] = {ALERT("nearby",155), {P(155,630,715,575,52)}},
    [PX_SND_SENT] = {EFFECT("sent",325), {F(64,1140,90),R(26),F(68,950,68),R(32),F(58,860,52),R(35),F(42,740,34)}},
    [PX_SND_DELIVERED] = {EFFECT("delivered",245), {C(245,690,810,650,78)}},
    [PX_SND_FAILED] = {EFFECT("failed",435), {C(315,710,670,440,85),R(20),P(100,490,475,395,45)}},
    [PX_SND_PIECE] = {EFFECT("piece",48), {T(48,1510,90)}},
    [PX_SND_WIN] = {EFFECT("win",1270), {C(155,550,660,615,80),R(35),C(165,640,740,710,89),R(35),P(205,725,880,805,92),R(50),C(390,825,990,835,100),R(30),C(205,745,825,635,72)}},
    [PX_SND_LOSE] = {EFFECT("lose",565), {C(200,755,790,600,75),R(55),C(310,570,565,405,74)}},
    [PX_SND_DRAW] = {EFFECT("draw",465), {C(200,615,685,600,74),R(65),C(200,615,685,600,71)}},
    [PX_SND_DICE] = {EFFECT("dice",840), {T(75,1360,74),T(55,980,60),T(63,1640,81),T(62,1180,75),T(48,1550,58),T(77,930,78),T(70,1280,63),T(88,1470,83),T(95,1050,61),T(100,1240,57),T(107,860,52)}},
    [PX_SND_TAP] = {EFFECT("tap",13), {T(13,1540,40)}},
    [PX_SND_HELLO] = {EFFECT("hello",520), {P(115,520,625,580,63),R(40),C(365,585,830,685,86)}},
    [PX_SND_SLEEP] = {EFFECT("sleep",585), {C(240,655,690,555,66),R(45),C(300,560,575,420,52)}},
    [PX_SND_LOW] = {{"low-battery",true,true,450}, {P(125,620,655,560,61),R(75),C(250,555,590,470,70)}},
    [PX_SND_ERROR] = {{"error",true,true,395}, {P(155,805,825,660,83),R(65),C(175,660,690,525,86)}},
    [PX_SND_MELLOW] = {ALERT("message-mellow",795), {C(205,543,600,500,77),R(50),C(540,545,715,485,92)}},
    [PX_SND_SHORT] = {ALERT("message-short",390), {P(120,620,690,570,67),R(30),C(240,670,815,615,94)}},
    // Classic call in two pairs. Leave room to breathe before the answer.
    [PX_SND_COO] = {EFFECT("coo",1260), {
        H(220,465,504,448,84), R(42), H(325,536,596,494,100), R(85),
        H(210,458,492,436,80), R(43), H(335,525,579,417,98)}},
    [PX_SND_KNOCK] = {ALERT("knock",248), {T(44,950,76),R(148),T(56,840,90)}},
    // A composed tune. Its notes come with the voice, not from here.
    [PX_SND_TUNE] = {EFFECT("tune",0), {R(1)}}
};

const px_sound_info_t *px_sound_info(int id)
{
    return (unsigned)id < PX_SND_COUNT ? &phrases[id].info : NULL;
}
int px_sound_find(const char *name)
{
    for (int i=0; i<PX_SND_COUNT; ++i) if (!strcmp(name, phrases[i].info.name)) return i;
    return -1;
}
int px_sound_level(const px_sound_settings_t *p, int id, bool viewer)
{
    const px_sound_info_t *s = px_sound_info(id);
    if (!s || !p->enabled || (id == PX_SND_TAP && !p->tap)) return PX_OFF;
    if (viewer && id != PX_SND_MESSAGE && id != PX_SND_HELLO) return PX_OFF;
    return s->notification ? p->notifications : p->effects;
}
bool px_sound_allow(px_sound_gate_t *gate, int id, uint32_t now)
{
    const px_sound_info_t *s = px_sound_info(id);
    if (!s) return false;
    if (!s->notification) return true;
    if (gate->announced && now - gate->last < 2000) return false;
    gate->announced = true;
    gate->last = now;
    return true;
}
bool px_voice_start(px_voice_t *v, int id, int level)
{
    if (!px_sound_info(id) || level < PX_QUIET || level > PX_MAX) return false;
    if (v->active && phrases[v->id].info.uninterrupted) return false;
    if (id == PX_SND_TUNE) return false;   // needs its notes: px_voice_start_tune
    *v = (px_voice_t){ .id=id, .level=level, .random=91, .active=true };
    return true;
}

// The note of a tune the voice has reached, as a held coo on the pitch.
static bool tune_note(px_voice_t *v, note_t *n)
{
    if (v->segment >= v->tune_len) return false;
    uint8_t code = v->tune[v->segment];
    int ms = PX_NOTE_STEPS(code) * v->tune_tempo * 5, hz = px_note_hz(code);
    v->note_ms = (uint16_t)ms;
    v->note_hz = (uint16_t)hz;
    if (hz) *n = (note_t){ (uint16_t)ms, (uint16_t)(hz*24/25), (uint16_t)hz, (uint16_t)(hz*49/50), 92, HOOT };
    else *n = (note_t)R(ms);
    return true;
}

bool px_voice_start_tune(px_voice_t *v, const uint8_t *notes, int count, int tempo, int level)
{
    if (count < 1 || count > 32 || level < PX_QUIET || level > PX_MAX) return false;
    if (v->active && phrases[v->id].info.uninterrupted) return false;
    *v = (px_voice_t){ .id=PX_SND_TUNE, .level=level, .random=91, .active=true, .tune_len=(uint8_t)count,
                       .tune_tempo=(uint8_t)(tempo < PX_TEMPO_MIN ? PX_TEMPO_MIN : tempo > PX_TEMPO_MAX ? PX_TEMPO_MAX : tempo) };
    memcpy(v->tune, notes, (size_t)count);
    return true;
}

int px_sound_drive(int sample, int level)
{
    if (level < PX_LOUD) return sample < -511 ? -511 : sample > 511 ? 511 : sample;
    /* More gain, then a soft knee that approaches full scale and never reaches past it. */
    int knee = level == PX_MAX ? 200 : 300, room = 511 - knee;
    int a = (sample < 0 ? -sample : sample) * (level == PX_MAX ? 32 : 17) / 10;
    if (a > knee) a = knee + (a - knee) * room / (room + a - knee);
    return sample < 0 ? -a : a;
}

static int wave(unsigned phase)
{
    static const int8_t quarter[] = {0,6,12,19,25,31,37,43,49,54,60,65,71,76,81,85,90,94,98,102,106,109,112,115,117,120,122,123,125,126,126,127,127};
    int i = (phase >> 9) & 63;
    int y = quarter[i > 32 ? 64-i : i];
    return (phase & 32768) ? -y : y;
}
static int slide(int a, int b, int t, int span) { return a + (b-a)*t/span; }

// One control update per millisecond. The two PWM backends share this contour.
static void shape(px_voice_t *v, const note_t *n, int t)
{
    int len=n->ms, peak=len*2/5;
    int pitch = t<peak ? slide(n->from,n->crest,t,peak) : slide(n->crest,n->to,t-peak,len-peak);
    int attack=len/4, release=len/3, flutter=100;
    if (n->kind==HOOT) {
        // Hold the vowel, then let it fall away. A little throat wobble
        // keeps the long notes round without the rapid pulses of a trill.
        int rise=len/4, fall=len*3/5;
        pitch=t<rise ? slide(n->from,n->crest,t,rise) :
              t<fall ? n->crest : slide(n->crest,n->to,t-fall,len-fall);
        pitch+=wave(t*340)*6/127;
        flutter=92+wave(t*1049)*8/127;
        attack=len/5;
        release=len*2/5;
    } else if (n->kind==COO || n->kind==PURR) {
        int dip=len/6;
        if (t<dip) pitch -= 40*wave(32768*t/dip)/127;
        pitch += wave(t*410)*9/127;
        int depth=n->kind==COO ? 16 : 43;
        flutter -= depth - depth*wave(t*(n->kind==COO ? 1245 : 1573))/127;
    } else if (n->kind==PECK || n->kind==WING) {
        attack=1;
        release=len-1;
        pitch += (int)(v->random >> 25)-64;
    }
    int env=t<attack ? 100*t/attack : t>=len-release ? 100*(len-1-t)/release : 100;
    if (n->kind==PECK) env=env*env/100;
    v->hz=pitch;
    v->volume=env*flutter*n->gain*(v->level==PX_QUIET ? 42 : 100)/1000000;
}

bool px_voice_next(px_voice_t *v, px_audio_t *out)
{
    *out=(px_audio_t){0};
    if (!v->active) return false;
    const note_t *n=&phrases[v->id].notes[v->segment];
    note_t sung;
    if (v->id==PX_SND_TUNE) {
        if (!tune_note(v,&sung)) { v->active=false; return false; }
        n=&sung;
    }
    if (!(v->offset%8)) shape(v,n,v->offset/8);
    v->phase += v->hz*65536u/PX_SOUND_RATE;
    v->random = 1664525u*v->random + 1013904223u;
    int noise=(int)(v->random>>24)-128;
    // The fundamental alone barely moves this piezo. Adjacent overtones
    // imply the lower pitch. Ease off the fourth near the measured peak.
    int fourth = v->hz < 590 ? 108 : v->hz < 820 ? 108-(v->hz-590)*90/230 : 18;
    int carrier = wave(v->phase)/4 + wave(2*v->phase)/2 + 2*wave(3*v->phase)
                + wave(4*v->phase)*fourth/100;
    if (n->kind==WING) carrier=noise+v->noise;
    if (n->kind==PECK) carrier=2*wave(v->phase*2)+noise/2;
    v->noise=noise;
    out->hz=v->hz;
    out->duty=v->volume*3;
    out->sample=px_sound_drive(carrier*v->volume/100,v->level);
    v->tick++;
    if (++v->offset==8u*n->ms) {
        v->offset=0;
        ++v->segment;
        if (v->id==PX_SND_TUNE) { if (v->segment>=v->tune_len) v->active=false; }
        else if (v->segment==12 || !phrases[v->id].notes[v->segment].ms) v->active=false;
    }
    return true;
}
