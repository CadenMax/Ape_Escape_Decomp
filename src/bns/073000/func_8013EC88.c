#include "ctx.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

typedef struct Entity {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    SVECTOR *unk74;
    SVECTOR *unk78;
    u8 pad7C[3];
    u8 unk7F;
    u8 pad80[8];
    Unk88 *unk88;
} Entity;

extern void func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013EC88(Entity *arg0) {
    SVECTOR sp20;
    SVECTOR sp28;
    SVECTOR *a;
    SVECTOR *b;
    u8 state;

    state = arg0->unk7F;
    if (state == 9) {
        arg0->unk5C = arg0->unk5C + 1;
        return;
    }
    if (state == 7) {
        return;
    }

    a = arg0->unk74;
    b = arg0->unk78;
    sp20.vx = (arg0->unk24 + a->vx) / 2;
    sp20.vy = a->vy;
    sp20.vz = (arg0->unk2C + a->vz) / 2;
    sp28.vx = (arg0->unk24 + b->vx) / 2;
    sp28.vy = b->vy;
    sp28.vz = (arg0->unk2C + b->vz) / 2;

    func_80058240(arg0, 0xC8, a->vx, a->vy, a->vz, 1, 0x203);
    func_80058240(arg0, 0xC8, b->vx, b->vy, b->vz, 1, 0x203);
    func_80058240(arg0, 0xC8, sp20.vx, sp20.vy, sp20.vz, 1, 0x203);
    func_80058240(arg0, 0xC8, sp28.vx, sp28.vy, sp28.vz, 1, 0x203);

    if (arg0->unk5C == ((arg0->unk88[arg0->unk7F].unk0 + arg0->unk88[arg0->unk7F].unk2) >> 1)) {
        Obj_PlaySE_80055424(arg0, 0x14);
    }
}
