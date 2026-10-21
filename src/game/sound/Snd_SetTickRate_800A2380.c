#include "ctx.h"
#include "sound.h"

extern SndCtl D_800F7680_sndCtl;
extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];

void Snd_SetTickRate_800A2380(s16 mode) {
    SndCtl *p = &D_800F7680_sndCtl;

    switch (mode) {
    case 0:
        p->rate = 0x3C;
        break;
    case 1:
        p->rate = 0x32;
        break;
    }
}

s32 func_800A23BC(s16 mode) {
    s32 mask = 0;
    u16 i;
    s32 bit;
    SndVoice *e;
    SndSeq *p = D_800F5B80_sndSeqs;

    for (i = 0; i < 24U; i++, p++) {
        switch (mode) {
        case 0:
            e = &D_800E08B0_sndVoices[i];
            bit = 0;

            if (e->isSE == 1) {
                bit = e->active == 1;
            }

            mask |= bit << i;
            break;
        case 1:
            e = &D_800E08B0_sndVoices[i];
            bit = 0;

            if (e->isSE == 0) {
                bit = e->active == 1;
            }

            mask |= bit << i;
            break;
        case 2:
            mask |= p->seActive << i;
            break;
        }
    }

    return mask;
}
