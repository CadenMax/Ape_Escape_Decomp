#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    s32 unk74;
    s32 unk78;
    u8 pad7C[3];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[6];
    AnimEntry *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xCA - 0xB2];
    s8 unkCA;
    s8 unkCB;
    u8 padCC[0xE0 - 0xCC];
    u32 unkE0;
} Entity;

extern Entity D_800E6A20_zako[];

extern void func_8013EE80(Entity *, Entity *);
extern void func_8013EE34(Entity *);
extern s32 func_80057160(Entity *, s32, s32);
extern void func_80051EB8(Entity *, s32);
extern s32 func_800567D8(Entity *, s32, s32, s32);
extern s32 func_80056BE4(s32, s32, s32);
extern void func_8013E934(s32, Entity *);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013EED0(Entity *e) {
    Entity *other;

    other = &D_800E6A20_zako[e->unkCA];
    if (!(((u32) e->unkE0 >> 3) & 1)) {
        e->unkA0 = 0x32;
        e->unkB0 = 0x5B;
        func_8013EE80(e, other);
        e->unkE0 |= 0x2000;
        e->unk74 = func_80057160(e, 0x12, -1);
        e->unk78 = func_80057160(e, 6, 0x45);
        e->unk80 = 1;
        e->unk7F = 4;
        e->unk5C = e->unk88[4].unk0;
        e->unkE0 |= 8;
    }
    func_8013EE80(e, other);
    func_8013EE34(e);
    if (other->unk81 == 0) {
        func_80051EB8(e, 0);
    }
    switch (e->unk80) {
    case 1:
        if (e->unk7F != other->unk7F + 4) {
            e->unk7F = other->unk7F + 4;
            e->unk5C = e->unk88[e->unk7F].unk0;
        }
        if (other->unk5C == 0) {
            if (func_800567D8(e, 0x5A, 0xB50, 0x600) != 0) {
                func_8013E934(func_80056BE4(0x4F, 0, e->unkCB), e);
                e->unk80 = 2;
                e->unk7F = 9;
                e->unk5C = e->unk88[e->unk7F].unk0;
                Obj_PlaySE_80055424(e, 0x53);
            }
        }
        break;
    case 2:
        if (other->unk80 != 1) {
            e->unk80 = 1;
        } else if (e->unk5C >= e->unk88[e->unk7F].unk2) {
            e->unk80 = other->unk80;
        } else {
            break;
        }
        e->unk7F = other->unk7F + 4;
        e->unk5C = other->unk5C + e->unk88[4].unk0;
        break;
    }
}
