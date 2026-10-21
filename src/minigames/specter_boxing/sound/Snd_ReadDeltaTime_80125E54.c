#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndCtl D_80170F00_sndCtl;
extern u8 *D_8016F3D4_sndSeqData;

void Snd_ReadDeltaTime_80125E54(u8 seq) {
    SndSeq *p;
    SndCtl *cfg;
    u8 *data;
    u8 i;
    u8 c;
    s32 period;
    s32 base;
    s32 v;
    s32 r;

    i = 0;
    p = D_8016F3F8_sndSeqs;
    cfg = &D_80170F00_sndCtl;
    p += seq;
    data = D_8016F3D4_sndSeqData;
    do {
        c = data[p->pos];
        p->pos++;
        p->wait <<= 7;

        if (c & 0x80) {
            p->wait |= c & 0x7F;
        } else {
            p->wait = p->wait | c;
            break;
        }

        i++;
    } while (i < 4);

    if (p->sePlaying != 0) {
        p->tempo = 60;
        p->resolution = 480;
    }

    if (p->tempo == 0) {
        return;
    }

    base = p->wait * 10;
    p->tickTotal = base;
    period = (p->tempo * p->resolution * 10) / (cfg->rate * 60);

    if (p->tickRound != 0) {
        p->tickRound = 0;
        v = base - (period - p->tickRem);
    } else {
        v = base + p->tickRem;
    }

    r = v % period;
    if (period < r * 2) {
        p->tickTotal = v + (period - r);
        p->tickRound = 1;
    } else {
        p->tickTotal = v - r;
    }

    p->tickRem = v % period;
    p->wait = p->tickTotal / period;
}
