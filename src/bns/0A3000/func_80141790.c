#include "ctx.h"

typedef struct Entry38 {
    char pad0[0xE];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} Entry38;

typedef struct Entry20 {
    char pad0[0x16];
    s16 unk16;
    char pad18[8];
} Entry20;

typedef struct S800F4410 {
    char pad0[0x214];
    Entry38 *unk214;
} S800F4410;

typedef struct Struct8014 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    s16 unk14;
} Struct8014;

extern Entry20 *D_800B4E24;
extern S800F4410 D_800F4410;

s32 func_80141790(Struct8014 *arg0) {
    s16 sp[8];
    s16 i;
    s16 count;
    Entry38 *e;
    s16 v;
    u16 t;

    sp[0] = arg0->unkC >> 8;
    sp[1] = arg0->unkC & 0xFF;
    sp[2] = arg0->unkE >> 8;
    sp[3] = arg0->unkE & 0xFF;
    sp[4] = arg0->unk10 >> 8;
    sp[5] = arg0->unk10 & 0xFF;
    sp[6] = arg0->unk12 >> 8;
    sp[7] = arg0->unk12 & 0xFF;
    i = 0;
    count = 0;
    for (; i < 8; i++) {
        v = sp[i];
        if (v >= 0 && v != 0xFF) {
            e = D_800F4410.unk214 + v;
            count++;
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
            t = e->unkE + i;
            e->unkE = t;
            D_800B4E24[(s16)t].unk16 = 0;
        }
    }
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk14 = arg0->unkA / count;
    return 0;
}
