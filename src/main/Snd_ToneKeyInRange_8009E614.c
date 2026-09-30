#include "ctx.h"

typedef struct Struct4EB0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[7];
    u8 unkC;
    u8 padD[3];
} Struct4EB0;

extern Struct4EB0 *D_800B4EB0_sndTone;

s32 Snd_ToneKeyInRange_8009E614(s32 arg0, u8 tone, u8 key) {
    Struct4EB0 *p;

    if ((arg0 & 0xFF) == 0xFF) {
        arg0 = 1;
    } else {
        p = D_800B4EB0_sndTone + (tone & 0xFF);
        D_800B4EB0_sndTone = p;
        arg0 = 0;
        if ((key & 0xFF) >= p->unk0) {
            arg0 = (p->unk1 < (key & 0xFF)) ^ 1;
        }
        D_800B4EB0_sndTone = p - (tone & 0xFF);
    }
    return arg0 & 0xFF;
}
