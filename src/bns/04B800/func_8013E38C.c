#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x4A - 0x46];
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    AnimEntry *unk88;
    u16 unk8C;
    char pad8E[0xA0 - 0x8E];
    s16 unkA0;
    char padA2[0xC9 - 0xA2];
    u8 unkC9;
    char padCA[0xCF - 0xCA];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Entity;

extern void func_8005868C(Entity *, s32);
extern s32 func_80058154(Entity *, s32);
extern void func_80056E70(Entity *, s32, s32);

void func_8013E38C(Entity *e) {
    s32 temp;

    if (((e->unkE0 >> 3) & 1) == 0) {
        e->unk44 = 0x118;
        e->unk4A = -0x4000;
        e->unkA0 = 0;
        e->unk7F = 0;
        e->unkE0 &= ~0x1000;
        e->unkE0 &= 0xFCFFFFFF;
        e->unkE0 |= 0x01000000;
        e->unk5C = e->unk88[0].unk0;
        if (e->unk8C != 0) {
            func_8005868C(e, 1);
        }
        e->unkE0 |= 8;
    }
    func_80058154(e, e->unk44);
    if (e->unkCF == 1) {
        func_80056E70(e, 2, 1);
        e->unkC9 = 0x32;
    }
    if (e->unkC9 != 0) {
        e->unkC9--;
        if (e->unkC9 == 0) {
            func_80056E70(e, 2, 3);
        }
    }
    temp = e->unk80;
    e->unkCF = 0;
    if (temp == 2) {
        if ((u32)e->unk5C >= (u32)e->unk88[e->unk7F].unk2) {
            e->unk80 = 1;
            if (e->unk7F == 3) {
                e->unk7F = 0;
                e->unk5C = e->unk88[0].unk0;
            } else {
                e->unk7F = temp;
                e->unk5C = e->unk88[2].unk0;
            }
        }
    }
}
