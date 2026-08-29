#include "ctx.h"

typedef struct Obj80140B80 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x20 - 0x0C];
    s16 unk20;
    s16 unk22;
} Obj80140B80;

typedef struct Ent2 {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[0x2C - 0x26];
    s16 unk2C;
    u8 pad2E[0x74 - 0x2E];
    SVECTOR *unk74;
    SVECTOR *unk78;
    u8 pad7C[0xE0 - 0x7C];
    u32 unkE0;
} Ent2;

extern Obj80140B80 D_80140B80;
extern SVECTOR D_80140BB8;
extern u8 D_800E78A5;
extern void func_800590EC(Obj80140B80 *, s32, s32);

void func_8013D918(Ent2 *arg0) {
    u32 flags;
    SVECTOR *a;
    SVECTOR *b;

    flags = arg0->unkE0;
    a = arg0->unk74;
    b = arg0->unk78;
    if ((flags >> 2) & 1) {
        arg0->unkE0 = flags & ~0x2000;
        a->vx = arg0->unk24;
        a->vz = arg0->unk2C;
        b->vx = arg0->unk24;
        b->vz = arg0->unk2C;
    } else {
        arg0->unkE0 = flags | 0x2000;
    }

    D_80140BB8.vx = (a->vx + b->vx) / 2;
    D_80140B80.x = D_80140BB8.vx;
    D_80140BB8.vy = (a->vy + b->vy) / 2;
    D_80140B80.y = D_80140BB8.vy;
    D_80140BB8.vz = (a->vz + b->vz) / 2;
    D_80140B80.unk20 = 0x96;
    D_80140B80.unk22 = 0x12C;
    D_80140B80.z = D_80140BB8.vz;

    if (D_800E78A5 >= 2) {
        func_800590EC(&D_80140B80, 0x96, 0x12C);
    }
}
