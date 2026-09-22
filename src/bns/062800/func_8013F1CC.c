#include "ctx.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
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
    u8 unk82;
    u8 unk83;
    s16 unk84;
    s16 unk86;
} Deb;

typedef struct Obj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x30];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
    u8 pad66[0xCB - 0x66];
    u8 unkCB;
} Obj;

extern Deb D_80145280[20];
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

#define RAND0() (t = D_800AE9D0 * 5 + 1, D_800AE9D0 = t, t >> 8)
#define RAND1() (t = D_800AE9D2 * 5 + 1, D_800AE9D2 = t, t >> 8)
void func_8013F1CC(Obj *obj) {
    Deb *p;
    s32 i;
    s32 a;
    u16 t;

    for (i = 0; i < 20; i++) {
        p = &D_80145280[i];
        p->x = obj->x + RAND1() - 0x80;
        p->y = obj->y - RAND1();
        p->z = obj->z + RAND1() - 0x80;
        a = RAND0() - 0x80;
        p->unk70 = a / 4 + ((obj->unk60 * 15) >> 11);
        p->unk74 = (RAND0() - 0x80) / 4 + ((obj->unk64 * 15) >> 11);
        p->unk72 = -RAND0() / 4 - 0x20;
        p->unk76 = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk78 = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk7A = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk80 = 0;
        p->unk7E = 0;
        p->unk7C = 0;
        p->unk83 = 0x1E;
        p->unk82 = obj->unkCB;
        p->unk84 = obj->y - 0x32;
        p->unk86 = (i % 3 + 2) << 12;
    }
}
