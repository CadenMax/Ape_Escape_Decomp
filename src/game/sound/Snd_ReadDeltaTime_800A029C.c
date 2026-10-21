#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndCtl D_800F7680_sndCtl;
extern u8 *D_800E1914_sndSeqData;

void Snd_ReadDeltaTime_800A029C(u8 seq) {
    SndSeq *p;
    SndCtl *cfg;
    u8 *data;
    u16 i;
    u32 c;
    s32 period;
    s32 base;
    s32 v;
    s32 r;

    i = 0;
    p = D_800F5B80_sndSeqs;
    cfg = &D_800F7680_sndCtl;
    p += seq;
    data = D_800E1914_sndSeqData;
    do {
        c = data[p->pos];
        p->pos++;
        p->wait <<= 7;

        if (c & 0x80) {
            p->wait |= c & 0x7F;
        } else {
            p->wait = c | p->wait;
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
