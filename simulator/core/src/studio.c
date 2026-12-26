// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "pixeon/card.h"
#include "pixeon/sound.h"
#include <string.h>

static unsigned roll(unsigned *n) { *n=1664525u*(*n)+1013904223u; return *n>>16; }
int px_song_pitch(const px_song_t *s,int d)
{
    static const uint8_t scale[4][8]={
        {0,2,4,5,7,9,11,12}, {0,2,3,5,7,8,10,12},
        {0,2,4,7,9,12,14,16}, {0,3,5,7,10,12,15,17}
    };
    return s->key+scale[s->scale][d-1];
}

void px_song_vary(px_song_t *s,int track,unsigned seed)
{
    /* Two related one-bar phrases. Bass anchors each half-bar, the second
     * line fills the gaps, and the last pair of beats resolves to the root. */
    static const uint8_t roots[][4]={{1,5,6,1},{1,6,4,1},{1,4,5,1},{1,3,4,1}};
    const uint8_t *root=roots[s->scale];
    static const uint8_t motifs[][8]={{1,0,3,0,5,0,3,0},{5,0,0,3,0,2,3,0},{1,0,5,4,0,3,0,2},{3,0,2,0,1,0,0,5}};
    const uint8_t *motif=motifs[(roll(&seed)+s->scale)%4];
    int accent=1+roll(&seed)%5;
    int shuf=roll(&seed)%3;
    for (int i=0;i<s->steps;i++) {
        int k=i%8, r=root[i/8], value=0;
        if (track==0) {
            int n=motif[k];
            if (s->scale==1) n=(int[]){1,0,0,5,0,0,3,0}[k];
            if (s->scale==2) n=(int[]){1,3,5,0,6,0,5,3}[k];
            if (s->scale==3) n=(int[]){1,0,0,0,3,0,0,5}[k];
            if (i==10 || i==20) n=accent;
            if (i>=8 && k>=4 && roll(&seed)%3==0) n=1+roll(&seed)%5;
            if (n) value=1+(r+n-2)%7;
            if (i==s->steps-4) value=1;
            if (i>s->steps-4) value=0;
        } else if (track==1) {
            if (k==2 || k==6 || (shuf==2 && k==5)) value=1+(r+(k==2 ? 1:3))%7;
            if (s->scale==1) value=(k==0 || k==5)?1+(r+1+shuf)%7:0;
            if (s->scale==3) value=(k==2 || k==6)?1+(r+2)%5:0;
            if (i==14) value=accent;
        } else if (track==2) {
            if (!k || (k==4+shuf && i<s->steps-4)) value=r;
            if (s->scale==1 && k>0) value=0;
            if (s->scale==2 && k%2==0) value=k%4?r+1:r;
            if (i==21 && shuf) value=accent;
        } else {
            if (k==0 || (k==6 && i%16<8 && shuf!=1)) value|=1;
            if (k==4) value|=2;
            if (k%2==0 && (k==2 || k==6 || shuf==0)) value|=4;
            if ((i%16==15 && shuf!=0) || (k==3 && shuf==2)) value|=8;
            if (s->scale==1) value=(int[]){1,0,0,4,8,0,4,0}[k];
            if (s->scale==2 && k==4) value|=1;
            if (i==7 && accent>3) value|=4;
        }
        px_put_cell(s->tracks+track,i,value);
    }
}
void px_song_make(px_song_t *s,int style,unsigned seed)
{
    static const uint8_t presets[][8]={
        /* bpm, key, scale, swing, lead, harmony, bass, kit */
        {104,0,0,1,PX_PLUCK,PX_KEYS,PX_BASS,0},
        {82,2,1,2,PX_BELL,PX_FLUTE,PX_BASS,1},
        {144,3,2,0,PX_CHIP,PX_MARIMBA,PX_PLUCK,2},
        {96,5,3,1,PX_PIGEON,PX_BELL,PX_BASS,0}
    };
    const uint8_t *p=presets[style&3];
    *s=(px_song_t){.bpm=p[0],.key=p[1],.scale=p[2],.swing=p[3],.steps=32};
    for (int j=0;j<4;j++) {
        px_track_t *t=s->tracks+j;
        t->instrument=p[j+4]; t->level=j==1?2:j==0?4:3;
        t->octave=j==0?2:j==2?0:1;
        t->gate=j==2?2:1;
        px_song_vary(s,j,roll(&seed));
    }
}

int px_song_fallback(const px_song_t *s,uint8_t *notes,int *tempo)
{
    if (!px_song_valid(s)) return 0;
    *tempo=(3000+s->bpm/2)/s->bpm;
    bool audible=false;
    for (int i=0;i<s->steps;i++) {
        int pitch=0;
        for (int j=0;j<4;j++) {
            const px_track_t *t=&s->tracks[j];
            int n=px_cell(t,i);
            if (!t->level || !n) continue;
            pitch=j==3?((n&1)?1:8):4+px_song_pitch(s,n);
            if (pitch>31) pitch-=12;
            audible=true;
            break;
        }
        notes[i]=PX_NOTE(pitch,0);
    }
    return audible?s->steps:0;
}

/* 8 kHz integer oscillator bank. Phase wraps at 65536. The lower registers
 * include upper partials so the small piezo can reproduce the rhythm. */
static int sine(unsigned phase)
{
    static const int8_t q[]={0,6,12,19,25,31,37,43,49,54,60,65,71,76,81,85,90,94,98,102,106,109,112,115,117,120,122,123,125,126,126,127,127};
    int i=(phase>>9)&63;
    return (phase&32768)?-q[i>32?64-i:i]:q[i>32?64-i:i];
}
static unsigned at(const px_song_t *s,unsigned step)
{
    unsigned ticks=step*120000u+(step&1)*s->swing*18000u;
    return (ticks+s->bpm/2)/s->bpm;
}
bool px_mix_start(px_mix_t *m,const px_song_t *s,int level,bool loop)
{
    if (!px_song_valid(s) || level<PX_QUIET || level>PX_MAX) return false;
    *m=(px_mix_t){.song=*s,.level=level,.loop=loop,.random=42};
    for (int j=0;j<4;j++) m->drum_age[j]=4096;
    return true;
}
/* A live edit can replace score data without resetting a playing loop.
 * Timing changes and explicit restarts go through px_mix_start instead. */
bool px_mix_live(px_mix_t *m,const px_song_t *s)
{
    if (!m->loop || !px_song_valid(s) || m->song.bpm!=s->bpm ||
        m->song.steps!=s->steps || m->song.swing!=s->swing) return false;
    m->song=*s;
    return true;
}
static void trigger(px_mix_t *m)
{
    static const unsigned delta[]={1072,1135,1203,1274,1350,1430,1515,1606,1701,1802,1909,2023};
    const px_song_t *s=&m->song;
    int k=m->step++;
    m->next=at(s,m->step);
    for (int j=0;j<4;j++) {
        const px_track_t *t=&s->tracks[j];
        int n=px_cell(t,k);
        if (!n || !t->level) continue;
        if (j==3) {
            for (int h=0;h<4;h++) if (n&(1<<h)) m->drum_age[h]=0;
            if (n&1) m->kick_phase=0;
            continue;
        }
        int pitch=px_song_pitch(s,n);
        int end=k+1;
        while (end<s->steps && end<k+(1<<t->gate) && !px_cell(t,end)) ++end;
        unsigned len=at(s,end)-m->sample;
        m->part[j].phase=m->part[j].age=0;
        m->part[j].delta=delta[pitch%12]<<(t->octave+pitch/12);
        m->part[j].length=len;
        m->part[j].release=len/5;
    }
}
static int voice(int id,unsigned p,unsigned inc,unsigned age,unsigned len,unsigned release)
{
    int a=sine(p),b=inc<15500?sine(2*p):0,c=inc<10600?sine(3*p):0;
    int y,attack=26;
    /* Keep a distinct fundamental when the high overtones exceed Nyquist. */
    if (inc>=15500) {
        if (id==PX_PIGEON) return a*(int)(age<120?age:120)/120*(int)(len-age<release?len-age-1:release)/(int)release;
        if (id==PX_BELL) id=PX_KEYS;
    }
    switch (id) {
    case PX_KEYS: y=(4*a+2*b+c)*1200/(6*(1200+(int)age));break;
    case PX_PLUCK: y=(3*a+3*b+2*c)*520/(5*(520+(int)age));break;
    case PX_BELL: y=(4*a+2*sine(p/100u*201u)+(inc<8000?sine(p/100u*389u):0))*2200/(5*(2200+(int)age));break;
    case PX_FLUTE: y=(6*a+b)/6;attack=144;break;
    case PX_BASS: y=(4*a+3*b+3*c)/8;break;
    case PX_CHIP: y=(4*a+2*c)/5+(inc<6300?sine(p*5)/4:0);break;
    case PX_MARIMBA: y=(4*a+b+(inc<7700?3*sine(p*4):0))*310/(4*(310+(int)age));break;
    default: y=(a+2*b+3*c)/5;attack=125;break;
    }
    if (age<(unsigned)attack) y=y*(int)age/attack;
    if (len-age<=release) y=y*(int)(len-age-1)/(int)release;
    return y;
}
static int drums(px_mix_t *m)
{
    const px_track_t *t=&m->song.tracks[3];
    int kit=t->instrument;
    int noise=(int)(roll(&m->random)>>8)-128, v=0;
    int left=m->step==m->song.steps?(int)(m->next-m->sample):48;
    for (int j=0;j<4;j++) {
        int len=(int[]){1190,840,280,530}[j];
        int age=m->drum_age[j];
        if (age>=len) continue;
        m->drum_age[j]++;
        int y;
        if (!j) {
            m->kick_phase+=840+kit*230+500000/(age+70);
            y=sine(m->kick_phase)+sine(2*m->kick_phase)/2+sine(4*m->kick_phase)/3;
        } else if (j==1) y=noise*3/4+sine(age*(1560+kit*500))/2;
        else if (j==2) y=(noise+sine(age*(25110-kit*1250)))/3;
        else y=sine(age*(5900+kit*1200))+sine(age*8980)/3;
        v+=y*(len-age)*(len-age)/(len*len);
    }
    if (left<48) v=v*(left-1)/48;
    return v*t->level;
}
bool px_mix_next(px_mix_t *m,int *sample)
{
    if (m->sample==m->next) {
        if (m->step==m->song.steps) {
            if (!m->loop || !m->step) return false;
            m->step=0;m->sample=0;
            for (int j=0;j<4;j++) m->drum_age[j]=4096;
        }
        trigger(m);
    }
    int total=drums(m);
    for (int j=0;j<3;j++) {
        if (m->part[j].age>=m->part[j].length) continue;
        unsigned age=m->part[j].age++, delta=m->part[j].delta;
        int id=m->song.tracks[j].instrument;
        if (id==PX_PIGEON) delta=delta*(990+sine(age*51)/10+(age<150?(int)age/4-37:0))/1000;
        if (id==PX_FLUTE) delta=delta*(1000+sine(age*42)/21)/1000;
        m->part[j].phase+=delta;
        total+=voice(id,m->part[j].phase,delta,age,m->part[j].length,m->part[j].release)*m->song.tracks[j].level;
    }
    total=total*(m->level==PX_QUIET?2:4)/13;
    if (m->level>=PX_LOUD) { *sample=px_sound_drive(total,m->level); m->sample++; return true; }
    /* Soft knee for simultaneous hard attacks. Leaves quiet notes untouched. */
    int a=total<0?-total:total;
    if (a>360) a=360+(a-360)*150/(150+a-360);
    *sample=total<0?-a:a;
    m->sample++;
    return true;
}
