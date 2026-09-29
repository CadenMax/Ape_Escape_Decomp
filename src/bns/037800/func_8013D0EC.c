#include "ctx.h"

typedef struct Entity {
    char pad0[0x50];
    s32 unk50;
    char pad54[0x5E - 0x54];
    u16 unk5E;
    char pad60[0x7F - 0x60];
    u8 unk7F;
    u8 unk80;
    char pad81[0xCF - 0x81];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    s32 unkE0;
} Entity;

extern u16 D_800AE9D2;
extern void func_8013D080(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013D0EC(Entity *e) {
    s32 flags;
    s32 sel;
    u8 t;

    if (e->unk5E == 2) {
        t = e->unk7F;
        if (t != 5) {
            if ((t == 0) || (t == 7)) {
                func_8013D080(e, 7);
            } else {
                func_8013D080(e, 5);
            }
            Obj_PlaySE_80055424(e, 0xB9);
            e->unkCF = 0;
            return;
        }
    }

    if ((e->unk80 == 1) && (((u32) e->unk50 >> 28) == 1)) {
        sel = (e->unk7F == 0) ? 6 : 3;
        func_8013D080(e, sel);
        e->unkCF = 0;
        return;
    }

    switch (e->unkCF) {
    case 1:
        flags = e->unkE0;
        if (!(flags & 1)) {
            e->unkE0 = flags | 1;
            func_8013D080(e, 1);
        } else {
            e->unkE0 = flags & ~1;
            if ((u32) (e->unk7F - 2) < 2U) {
                func_8013D080(e, 5);
            }
        }
        break;
    case 3:
        if ((u32) (e->unk7F - 3) >= 2U) {
            D_800AE9D2 = D_800AE9D2 * 5 + 1;
            sel = ((s32) (((u32) (D_800AE9D2 >> 8) * 5) >> 7) < 5) ? 3 : 4;
            func_8013D080(e, sel);
        }
        break;
    }
    e->unkCF = 0;
}
