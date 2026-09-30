#include "ctx.h"

typedef struct Unk170F44 {
    u8 unk0;
    u8 unk1;
    u8 pad[14];
} Unk170F44;

extern Unk170F44 *D_80170F44_sndTone;

s32 Snd_ToneKeyInRange_801241E8(s32 arg0, u8 arg1, u8 arg2) {
    Unk170F44 *p;

    if ((arg0 & 0xFF) == 0xFF) {
        arg0 = 1;
    } else {
        p = D_80170F44_sndTone + (arg1 & 0xFF);
        D_80170F44_sndTone = p;
        arg0 = 0;
        if ((arg2 & 0xFF) >= p->unk0) {
            arg0 = (p->unk1 < (arg2 & 0xFF)) ^ 1;
        }
        D_80170F44_sndTone = p - (arg1 & 0xFF);
    }
    return arg0 & 0xFF;
}
