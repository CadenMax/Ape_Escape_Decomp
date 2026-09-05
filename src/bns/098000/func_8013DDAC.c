#include "ctx.h"

typedef struct Obj {
    /* 0x000 */ s8 pad0[0x24];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s8 pad30[0x70 - 0x30];
    /* 0x070 */ u8 unk70;
    /* 0x071 */ s8 pad71[0xAA - 0x71];
    /* 0x0AA */ s16 unkAA;
} Obj;

extern s32 D_80140CF4;
extern volatile u32 D_800EC410;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_8013DDAC(Obj *a, Obj *b) {
    s32 ang;
    s32 y;
    volatile s32 *p;

    p = &a->unk24;
    ang = (b->unkAA + ((a->unk70 << 12) / D_80140CF4)) % 4096;
    a->unk24 = b->unk24 + ((func_8002FC40(ang) * 300) >> 12);
    p[2] = b->unk2C + ((func_8002FB70(ang) * 300) >> 12);
    y = ((func_8002FB70((ang + (((D_800EC410 % 60) << 12) / 60)) & 0xFFF) * 100) >> 12) - 600;
    p[1] = b->unk28 + y;
}
