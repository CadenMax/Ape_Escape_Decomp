#include "ctx.h"

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
    u8 pad812E[0x818E - 0x812E];
    s16 unk818E;
} UnkEC410;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 padC[0x20 - 0xC];
    s32 unk20;
} UnkF4E70;

extern UnkEC410 D_800EC410;
extern UnkF4E70 D_800F4E70;
extern void Hud_DrawMonkeyIcons_8005F310(s32, s32);

s32 func_8009537C(void) {
    s16 vol;
    s16 t;
    s32 w;

    if (D_800EC410.unk812C == 0x1F) {
        return 0;
    }
    vol = 0;
    switch (D_800F4E70.unkA) {
    case 0:
        t = 0x28;
        D_800F4E70.unkA = 1;
        D_800F4E70.unk8 = t;
        vol = t;
        break;
    case 1:
        t = D_800F4E70.unk8 - 2;
        D_800F4E70.unk8 = t;
        if (t < 0) {
            D_800F4E70.unkA = 2;
            D_800F4E70.unk8 = 0x28;
        } else {
            vol = t;
        }
        break;
    case 2:
        D_800F4E70.unk8 -= 1;
        if (D_800F4E70.unk8 < 0) {
            D_800F4E70.unkA = 3;
            D_800F4E70.unk8 = 0x28;
        }
        break;
    case 3:
        t = D_800F4E70.unk8 - 2;
        D_800F4E70.unk8 = t;
        if (t < 0) {
            D_800F4E70.unkA = 4;
            vol = 0x28 - t;
            w = vol;
        } else {
            vol = 0x28 - t;
            w = vol;
        }
        if (w < 0) vol = 0;
        break;
    case 4:
        D_800F4E70.unk20 &= ~4;
        return 0;
    }
    if (D_800EC410.unk818E > 0) {
        Hud_DrawMonkeyIcons_8005F310(0x136, vol + 0xD0);
    }
    return 0;
}
