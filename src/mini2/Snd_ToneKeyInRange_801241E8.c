#include "ctx.h"

typedef struct Unk170F44 {
    u8 unk0;
    u8 unk1;
    u8 pad[14];
} Unk170F44;

extern Unk170F44 *D_80170F44_sndTone;

s32 Snd_ToneKeyInRange_801241E8(s32 arg0, u8 tone, u8 key) {
    Unk170F44 *p;

    if ((arg0 & 0xFF) == 0xFF) {
        arg0 = 1;
    } else {
        p = D_80170F44_sndTone + (tone & 0xFF);
        D_80170F44_sndTone = p;
        arg0 = 0;
        if ((key & 0xFF) >= p->unk0) {
            arg0 = (p->unk1 < (key & 0xFF)) ^ 1;
        }
        D_80170F44_sndTone = p - (tone & 0xFF);
    }
    return arg0 & 0xFF;
}
