#include "ctx.h"

typedef struct S704 {
    u8 unk0[0xC];
    u8 unkC;
    u8 unkD[3];
} S704;

typedef struct S700 {
    u8 unk0[2];
    u8 unk2;
} S700;

typedef struct S70C {
    u8 unk0[4];
    u8 unk4;
} S70C;

extern S704 *D_80180704_sndTone;
extern S700 *D_80180700_sndProgram;
extern S70C *D_8018070C_sndChannel;
extern u8 D_8013FB00_sndPanCurve[];

u8 Snd_CalcPan_8012FF58(u8 arg0, u8 arg1) {
    D_80180704_sndTone += arg1;
    if (arg0 == 4) {
        arg0 = D_80180704_sndTone->unkC;
    } else {
        arg0 = D_8013FB00_sndPanCurve[(D_8013FB00_sndPanCurve[(D_80180704_sndTone->unkC >> 2) + ((D_80180700_sndProgram->unk2 >> 2) << 5)] >> 2) + ((D_8018070C_sndChannel->unk4 >> 2) << 5)];
    }
    D_80180704_sndTone -= arg1;
    return arg0;
}
