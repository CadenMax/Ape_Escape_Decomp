#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x16];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x10];
    u16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    char pad81[0x7];
    AnimEntry *unk88;
    char pad8C[0x14];
    s16 unkA0;
    char padA2[0x12];
    s32 unkB4;
    char padB8[0x28];
    u32 unkE0;
} Entity;

extern u8 D_800E7860[];

extern void func_80058154(Entity *, s16);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void func_8013D3BC(s32, s32, s32);
extern s32 func_8005830C(Entity *, s32);
extern void func_80051DEC(Entity *);
extern void func_80051E54(Entity *);
extern void func_80051EB8(Entity *, s32);

void func_8013DC64(Entity *e) {
    s32 state;
    u32 flags;
    u16 frame;
    u16 base;

    if (!((e->unkE0 >> 3) & 1)) {
        e->unk48 = 1;
        e->unk4A = -0x7DFD;
        e->unk44 = 0xC8;
        e->unkA0 = 0xC8;
        e->unk7F = 0;
        e->unkE0 &= ~0x1000;
        e->unk5C = e->unk88->unk0;
        e->unkE0 |= 8;
    }
    func_80058154(e, e->unk44);
    state = e->unk80;
    switch (state) {
    case 1:
        if (e->unk5C >= e->unk88[e->unk7F].unk2) {
            e->unk80 = 2;
            e->unk7F = state;
            e->unk5C = e->unk88[1].unk0;
            Obj_PlaySE_80055424(e, 0x79);
            e->unkE0 &= ~1;
            e->unkB4 = func_80058240(e, 0xFA, e->unk24, e->unk28, e->unk2C, 0xA01, 0x203);
            func_8013D3BC(e->unk24, e->unk28, e->unk2C);
        }
        break;
    case 2:
        if (func_8005830C(e, 0) == 6) {
            e->unkE0 |= 1;
        }
        flags = e->unkE0;
        if (!(flags & 1)) {
            base = e->unk88[e->unk7F].unk0;
            frame = e->unk5C;
            if (frame == base + 1) {
                e->unkE0 = flags | 0x4002;
                func_80051DEC(e);
            } else if (frame == base + 0x2A) {
                func_80051E54(e);
                e->unkE0 &= ~0x4000;
                e->unkE0 &= ~2;
            }
        }
        if (e->unk5C >= e->unk88[e->unk7F].unk2) {
            func_80051EB8(e, 0);
            D_800E7860[1]--;
        }
        break;
    }
}
