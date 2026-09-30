#include "ctx.h"
#include "player.h"

typedef struct SubB4 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x2C - 0x0C];
    u32 unk2C;
} SubB4;

typedef struct Sub88 {
    u8 pad0[8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
} Sub88;

typedef struct Actor {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[0x2C - 0x26];
    s16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u8 pad5E[0x7E - 0x5E];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x84 - 0x82];
    u8 unk84;
    u8 pad85[0x88 - 0x85];
    Sub88 *unk88;
    u8 pad8C[0x96 - 0x8C];
    s16 unk96;
    u8 pad98[0xB4 - 0x98];
    SubB4 *unkB4;
} Actor;

extern Player D_800EC2A0_player;
extern s32 D_8014389C;
extern s32 D_80143898;

extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern s32 func_800721D0(s32);
extern s32 func_800525C0(Actor *, s32);
extern void func_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Actor *, s32);

s32 func_8013EE1C(Actor *arg0) {
    SVECTOR sp18;
    SubB4 *temp_s1;

    temp_s1 = arg0->unkB4;
    if (arg0->unk84 != 0) {
        return 0;
    }
    if ((temp_s1->unk2C >> 0x1C) != 0xB) {
        return 0;
    }
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->unk24), (s16) (D_800EC2A0_player.posZ - arg0->unk2C), 0, 0x1000);
    if (func_800525C0(arg0, func_800721D0((u16) temp_s1->unk2C & 0xFFF)) != 0) {
        if (arg0->unk7E == 0x2C) {
            arg0->unk80 = 8;
        } else {
            arg0->unk80 = 4;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88->unk8;
            arg0->unk81 = 4;
            arg0->unk96 = -0xA0;
            D_8014389C += 1;
            if (D_8014389C == 4) {
                D_80143898 = 1;
            }
        }
    } else {
        arg0->unk80 = 3;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
    }
    sp18.vx = temp_s1->x;
    sp18.vy = temp_s1->y;
    sp18.vz = temp_s1->z;
    func_8006B42C(&sp18);
    Obj_PlaySE_80055424(arg0, 0x15);
    Obj_PlaySE_80055424(arg0, 0xB8);
    arg0->unk84 = 0x14;
}
