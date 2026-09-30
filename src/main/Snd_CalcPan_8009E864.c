#include "ctx.h"

typedef struct Struct4EB0 {
    u8 unk0[0xC];
    u8 unkC;
    u8 unkD[3];
} Struct4EB0;

typedef struct Struct4EA8 {
    u8 unk0[2];
    u8 unk2;
} Struct4EA8;

typedef struct Struct4EA0 {
    u8 unk0[4];
    u8 unk4;
} Struct4EA0;

extern Struct4EB0 *D_800B4EB0_sndTone;
extern Struct4EA8 *D_800B4EA8_sndProgram;
extern Struct4EA0 *D_800B4EA0_sndChannel;
extern u8 D_800B3E50_sndPanCurve[];

s32 Snd_CalcPan_8009E864(s32 arg0, s32 toneIdx) {
    Struct4EB0 *p;

    p = D_800B4EB0_sndTone + (toneIdx & 0xFF);
    D_800B4EB0_sndTone = p;
    if ((arg0 & 0xFF) == 4) {
        arg0 = p->unkC;
    } else {
        arg0 = D_800B3E50_sndPanCurve[(D_800B3E50_sndPanCurve[(p->unkC >> 2) + ((D_800B4EA8_sndProgram->unk2 >> 2) << 5)] >> 2) + ((D_800B4EA0_sndChannel->unk4 >> 2) << 5)];
    }
    D_800B4EB0_sndTone = D_800B4EB0_sndTone - (toneIdx & 0xFF);
    return arg0 & 0xFF;
}
