#include "ctx.h"

typedef struct SubB {
    u8 pad0[0x10];
    u16 unk10;
    u8 pad12[0xA];
    u16 unk1C;
} SubB;

typedef struct Ent {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[4];
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    u8 pad81[7];
    SubB *unk88;
    u8 pad8C[0x1C];
    s16 unkA8;
    u8 padAA[0x36];
    s32 unkE0;
} Ent;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013E670(Ent *, s32);
extern void func_8013E22C(Ent *);

void func_8013E8A0(Ent *e) {
    if (Player_WithinXZ_80057114(e->unk24, e->unk2C, 0x800) != 0) {
        func_8013E670(e, 1);
        e->unk7F = 7;
        e->unkE0 |= 0x40;
        e->unk5C = e->unk88->unk1C;
    } else {
        func_8013E670(e, 0);
        e->unk7F = 4;
        e->unkE0 &= ~0x40;
        e->unk5C = e->unk88->unk10;
    }
    e->unk80 = 6;
    e->unkA8 = 0;
    func_8013E22C(e);
}
