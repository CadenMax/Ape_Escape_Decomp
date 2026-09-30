#include "ctx.h"

typedef struct Unk170F44 {
    u8 unk0;
    u8 unk1;
    u8 pad2[10];
    u8 unkC;
    u8 padD[3];
} Unk170F44;

typedef struct Unk170F40 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Unk170F40;

typedef struct Unk170F4C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} Unk170F4C;

extern Unk170F44 *D_80170F44_sndTone;
extern Unk170F40 *D_80170F40_sndProgram;
extern Unk170F4C *D_80170F4C_sndChannel;
extern u8 D_801354CC_sndPanCurve[];

s32 Snd_CalcPan_80124438(s32 arg0, s32 arg1) {
    Unk170F44 *p;

    p = D_80170F44_sndTone + (arg1 & 0xFF);
    D_80170F44_sndTone = p;
    if ((arg0 & 0xFF) == 4) {
        arg0 = p->unkC;
    } else {
        arg0 = D_801354CC_sndPanCurve[(D_801354CC_sndPanCurve[(p->unkC >> 2) + ((D_80170F40_sndProgram->unk2 >> 2) << 5)] >> 2) + ((D_80170F4C_sndChannel->unk4 >> 2) << 5)];
    }
    D_80170F44_sndTone = D_80170F44_sndTone - (arg1 & 0xFF);
    return arg0 & 0xFF;
}
