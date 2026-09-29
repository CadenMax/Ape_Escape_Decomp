#include "ctx.h"

typedef struct Entry {
    u8 pad00[0x14];
    s32 unk14;
    u8 pad18[0x0C];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x40];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82;
    u8 unk83;
    u8 pad84[2];
    s16 unk86;
} Entry;

typedef struct Big {
    u8 pad[0x4078];
} Big;

typedef struct Glob {
    u8 pad00[0xC];
    s32 unk0C;
    u8 pad10[0x70];
    Big arr[1];
} Glob;

extern Glob D_800EC410;
extern u8 D_800E7DC0[];
extern Entry D_80145280[20];

extern s32 func_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Entry *, s32);
extern void Model_ProjectVerts_80016A80(Entry *);
extern void func_80016EDC(Big *, u8 *, Entry *);

void func_8013F4B4(void) {
    s32 sp10[3];
    Entry *base;
    Entry *e;
    s32 i;
    s32 t;

    base = D_80145280;
    for (i = 0; i < 20; i++) {
        e = &base[i];
        if (e->unk83 != 0) {
            e->unk83--;
            e->unk24 += e->unk70;
            e->unk28 += e->unk72;
            e->unk2C += e->unk74;
            e->unk72 += 7;
            e->unk7C = (e->unk7C + e->unk76) % 4096;
            e->unk7E = (e->unk7E + e->unk78) % 4096;
            e->unk80 = (e->unk80 + e->unk7A) % 4096;
            if (func_80051430(&e->unk24, 0, 0) == 0) {
                func_80030FC0(&e->unk7C, e->unk14);
                t = e->unk86;
                sp10[2] = t;
                sp10[1] = t;
                sp10[0] = t;
                func_80030E80(e->unk14, sp10);
                Model_PoseBones_800157A0(e, 3);
                Model_ProjectVerts_80016A80(e);
                func_80016EDC(&D_800EC410.arr[D_800EC410.unk0C], D_800E7DC0, e);
            }
        }
    }
}
