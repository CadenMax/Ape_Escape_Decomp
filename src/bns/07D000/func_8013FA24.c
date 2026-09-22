#include "ctx.h"

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x74 - 0x4C];
    s32 unk74;
    s32 unk78;
    s8 unk7C;
    s8 unk7D;
    char pad7E[3];
    s8 unk81;
    char pad82[0x8C - 0x82];
    u16 unk8C;
    s8 unk8E;
    char pad8F[0xA0 - 0x8F];
    s16 unkA0;
    char padA2[2];
    s16 unkA4;
    char padA6[0xB0 - 0xA6];
    s16 unkB0;
    char padB2[0xCD - 0xB2];
    s8 unkCD;
    char padCE[0xDC - 0xCE];
    s8 unkDC;
    char padDD[3];
    union {
        u32 w;
        struct {
            u32 lo:24;
            u32 mode:2;
            u32 hi:6;
        } b;
    } unkE0;
} Entity;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_8013F9F4(Entity *);
extern s32 D_80142000;

void func_8013FA24(Entity *arg0) {
    s32 t;

    arg0->unkA0 = 0xC8;
    arg0->unkB0 = 0x5B;
    arg0->unk81 = 0x14;
    arg0->unk44 = 0xC8;
    arg0->unk7D = 0xA;
    arg0->unk46 = 0x2BC;
    arg0->unk48 = 0x800;
    arg0->unk4A = -0x3EFF;
    arg0->unkCD = 1;
    arg0->unkE0.w |= 0x200000;
    arg0->unkDC = 6;
    arg0->unkE0.b.mode = 1;
    arg0->unkE0.w |= 0x2000;
    arg0->unk74 = func_80057160(arg0, 0x16, 0x14E);
    arg0->unkA4 = 0x320;
    arg0->unk7C = -1;
    arg0->unk8E = 1;
    D_80142000 = 0;
    arg0->unkE0.w &= ~0x40;
    t = arg0->unk8C;
    arg0->unkE0.w &= ~0x1000;
    if (t != 0) {
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
    }
    func_8013F9F4(arg0);
}
