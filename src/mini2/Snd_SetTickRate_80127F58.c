#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00;
extern SndSeq D_8016F3F8[];
extern SndVoice D_8016E370[];

void Snd_SetTickRate_80127F58(s16 mode) {
    SndCtl *p = &D_80170F00;
    switch (mode) {
    case 0:
        p->rate = 0x3C;
        break;
    case 1:
        p->rate = 0x32;
        break;
    }
}

s32 func_80127F94(s16 mode) {
    s32 mask = 0;
    u8 i;
    s32 bit;
    SndVoice *e;
    SndSeq *p = D_8016F3F8;

    for (i = 0; i < 24U; i++, p++) {
        switch (mode) {
        case 0:
            e = &D_8016E370[i];
            bit = 0;
            if (e->isSE == 1) {
                bit = e->active == 1;
            }
            mask |= bit << i;
            break;
        case 1:
            e = &D_8016E370[i];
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
