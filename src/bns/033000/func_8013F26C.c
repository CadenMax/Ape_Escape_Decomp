#include "ctx.h"

typedef struct SubA {
    u8 pad0[8];
    u16 unk8;
} SubA;

typedef struct Entity {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    SubA *unk88;
    u8 pad8C[0xE];
    s16 unk9A;
    u8 pad9C[2];
    s16 unk9E;
    u8 padA0[6];
    s16 unkA6;
    u8 padA8[0x1A];
    s16 unkC2;
    u8 padC4[2];
    s16 unkC6;
} Entity;

typedef struct UnkD {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
} UnkD;

extern UnkD D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s16 a, s16 b, s16 c);
extern void Obj_PlaySE_80055424(Entity *e, s32 b);

void func_8013F26C(Entity *e) {
    if ((u32) (e->unk80 - 2) >= 2U) {
        if (Player_WithinXZ_80057114(e->unk9A, e->unk9E, e->unkA6) != 0) {
            e->unk80 = 2;
            e->unk7F = 2;
            e->unk5C = e->unk88->unk8;
            Obj_PlaySE_80055424(e, 0xB3);
            e->unkC2 = D_800EC2A0_player.unk24;
            e->unkC6 = D_800EC2A0_player.unk2C;
        }
    }
}
