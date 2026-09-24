#include "ctx.h"

typedef struct Box {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[0x2A - 0x1E];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x38 - 0x30];
} Box;

typedef struct Big {
    u8 pad0[0x8214];
    Box *unk8214;
    u8 pad8218[0x828C - 0x8218];
    s16 unk828C;
    u8 pad828E[0x829C - 0x828E];
    s16 unk829C;
} Big;

typedef struct Out {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
} Out;

extern Big D_800EC410;

s32 func_80079858(s32 x, s32 y, s32 z) {
    Out *out;
    Box *box;
    s16 i;
    s32 ret;
    s16 f;
    s16 d;
    s16 top;
    s16 h;
    s16 v;
    s32 fl;
    s16 fd;

    out = (Out *)0x1F8003D4;
    ret = 0;
    out->unk0 = 0;
    out->unk2 = 0;
    out->unk4 = 0;
    out->unk6 = 0;
    out->unk8 = 0;
    out->unkA = 0;
    out->unkC = 0;
    out->unkE = 0;
    out->unk10 = 0;
    out->unk12 = 0;
    out->unk14 = 0;
    out->unk16 = 0;
    out->unk18 = 0;
    D_800EC410.unk829C = -1;
    for (i = D_800EC410.unk828C - 1; i >= 0; i--) {
        box = &D_800EC410.unk8214[i];
        fl = box->unk12;
        f = fl;
        if ((f & 0xFF) != 9) continue;
        if (x < box->unk0 - box->unk6) continue;
        if (box->unk0 + box->unk6 < x) continue;
        if (z < box->unk4 - box->unkA) continue;
        if (box->unk4 + box->unkA < z) continue;
        if (y < box->unk2 - box->unk8) continue;
        top = box->unk2;
        h = box->unk8;
        if (box->unk2 < y) continue;
        f = (f & 0xF00) << 4;
        out->unk10 = h;
        fd = top - h;
        d = fd;
        if (d <= y && y - 0x40 < d) {
            v = 2;
        } else {
            d = fd;
            if (y - 0x40 < d) {
                v = 0;
            } else {
                v = 0; if (d > y - 0xC0) v = 1;
            }
        }
        out->unk0 = f | v;
        out->unk2 = box->unk1C;
        out->unk4 = box->unk14;
        out->unk6 = box->unk16;
        out->unk8 = box->unk0;
        out->unkA = box->unk2;
        out->unkC = box->unk4;
        out->unkE = box->unk6;
        out->unk12 = box->unkA;
        out->unk14 = box->unk2A * 0x1000;
        out->unk16 = box->unk2C * 0x1000;
        out->unk18 = box->unk2E * 0x1000;
        ret = out->unk0;
        D_800EC410.unk829C = i;
        break;
    }
    return ret;
}
