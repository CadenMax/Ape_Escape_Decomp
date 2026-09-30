#include "ctx.h"

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x396];
    s16 unk3A0;
    u8 pad3A2[0x488];
    s16 unk82A;
    s16 unk82C;
    s16 unk82E;
    u8 pad830[0x398];
    s16 unkBC8;
    s16 unkBCA;
} G;

typedef struct {
    u8 pad0[0x3B0];
    u8 *unk3B0;
    s16 unk3B4;
    u8 pad3B6[2];
    u16 *unk3B8;
    s16 unk3BC;
} Obj;

extern G D_80146380_boxers;
extern s16 D_80146BB0[];
extern u8 *D_800BCE80_anims;

void Boxing_ResetBoxerPositions_8010A298(void) {
    D_80146380_boxers.unk6 = -0x80;
    D_80146380_boxers.unk3A0 = 0;
    D_80146380_boxers.unk2 = 0;
    D_80146380_boxers.unk4 = 0;
    D_80146380_boxers.unk8 = 0;
    D_80146380_boxers.unkBC8 = 1;
    D_80146380_boxers.unk82A = 0;
    D_80146380_boxers.unk82C = 0;
    if (D_80146380_boxers.unkBCA >= 0x14) {
        D_80146380_boxers.unk82E = 0x78;
    } else {
        D_80146380_boxers.unk82E = 0x80;
    }
    D_80146BB0[0] = 0x800;
}

s16 func_8010A2F4(s32 a, s32 b) {
    s32 r;

    b -= a;
    if (b & 0x800) {
        r = b | 0xF000;
    } else {
        r = b & 0xFFF;
    }
    return r;
}

s32 func_8010A31C(Obj *o) {
    s16 v;

    v = *o->unk3B8++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->unk3B8 += v;
            break;
        case 0x8100:
            o->unk3B8 -= 2;
            return 1;
        case 0x8000:
            o->unk3BC = v & 0xFF;
            break;
        }
        v = *o->unk3B8++;
    }
    o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[v];
    return 0;
}
