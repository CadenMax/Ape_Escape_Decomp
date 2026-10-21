#include "ctx.h"
#include "sound.h"

extern SndCtl D_801806C0_sndCtl;
extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];

void Snd_SetTickRate_80133A78(s16 mode) {
    SndCtl *p = &D_801806C0_sndCtl;

    switch (mode) {
    case 0:
        p->rate = 0x3C;
        break;
    case 1:
        p->rate = 0x32;
        break;
    }
}

s32 func_80133AB4(s16 mode) {
    s32 mask = 0;
    u8 i;
    s32 bit;
    SndVoice *e;
    SndSeq *p = D_8017EBB8_sndSeqs;

    for (i = 0; i < 24U; i++, p++) {
        switch (mode) {
        case 0:
            e = &D_8017DB30_sndVoices[i];
            bit = 0;

            if (e->isSE == 1) {
                bit = e->active == 1;
            }

            mask |= bit << i;
            break;
        case 1:
            e = &D_8017DB30_sndVoices[i];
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
