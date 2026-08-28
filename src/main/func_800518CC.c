#include "ctx.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Actor {
    u8 pad0[0x14];
    MATRIX *unk14;
    u8 pad18[0x60 - 0x18];
    Vec8 unk60;
    u8 pad68[0xAC - 0x68];
    s16 unkAC;
    u8 padAE[0xC2 - 0xAE];
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    u8 unkC8;
    u8 padC9[0xD4 - 0xC9];
    u16 unkD4;
    u16 unkD6;
    u8 padD8[0xE0 - 0xD8];
    u32 unkE0;
} Actor;

extern s8 D_800E78AE;

extern void func_8001486C(Vec8 *, MATRIX *);
extern void func_80014824(Vec8 *, MATRIX *);
extern void func_80030FC0(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);

void func_800518CC(Actor *arg0) {
    SVECTOR sp10;
    VECTOR sp18;
    VECTOR sp28;
    s32 temp;
    s32 val;
    u8 c8;

    temp = (arg0->unkE0 >> 22) & 3;
    if (temp == 0) {
        func_80014824(&arg0->unk60, arg0->unk14);
    } else if (temp == 1) {
        sp10.vx = arg0->unkD4;
        sp10.vy = (0x1C00 - arg0->unkAC) % 4096;
        sp10.vz = arg0->unkD6;
        func_80030FC0(&sp10, arg0->unk14);
    } else {
        func_8001486C(&arg0->unk60, arg0->unk14);
    }

    c8 = arg0->unkC8;
    if (c8 != 0xA || D_800E78AE != 0) {
        if (c8 == 0xFF) {
            sp18.vx = arg0->unkC2;
            sp18.vy = arg0->unkC4;
            sp18.vz = arg0->unkC6;
        } else {
            val = D_800E78AE;
            if (val == 0) {
                val = arg0->unkC8;
            }
            sp18.vz = (val << 12) / 10;
            sp18.vy = sp18.vz;
            sp18.vx = sp18.vz;
        }
        func_80030E80(arg0->unk14, &sp18);
    }

    if ((u8)arg0->unkE0 >> 7) {
        sp28.vz = 0x14CC;
        sp28.vx = 0x14CC;
        sp28.vy = 0x600;
        func_80030E80(arg0->unk14, &sp28);
    }
}
