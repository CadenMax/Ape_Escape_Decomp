#include "ctx.h"
#include "player.h"

typedef struct Sub88 {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[0x10 - 0x6];
    /* 0x10 */ u16 unk10;
} Sub88;

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 pad2E[0x5C - 0x2E];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ u8 pad60[0x7F - 0x60];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 pad82[0x88 - 0x82];
    /* 0x88 */ Sub88 *unk88;
    /* 0x8C */ u8 pad8C[0x96 - 0x8C];
    /* 0x96 */ s16 unk96;
    /* 0x98 */ u8 pad98[0xD4 - 0x98];
    /* 0xD4 */ s16 unkD4;
    /* 0xD6 */ s16 unkD6;
    /* 0xD8 */ u8 padD8[0xE0 - 0xD8];
    /* 0xE0 */ s32 unkE0;
} Entity;

extern Player D_800EC2A0_player;

extern void func_800A3820(void *, s32, s32);
extern s32 func_8013E864(void);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80057524(Entity *, s32, s32, s32, s32);
extern void func_80052058(Entity *, s32);
extern void Obj_TurnToward_8005687C(Entity *, s32, s32, s32, s32);

s32 func_8013E970(Entity *e) {
    SVECTOR sp18;
    SVECTOR sp20;

    if (e->unk80 != 5 && e->unk80 != 2 && func_8013E864() != 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.vx = e->unk24;
        sp20.vy = e->unk28;
        sp20.vz = e->unk2C;
        sp18 = sp20;
        Effect_Spawn_80069918(5, &sp18);
        Effect_Spawn_80069918(0x108, &sp18);

        e->unk5E = 0;
        if (e->unk81 != 0) {
            e->unk81--;
            if (e->unk81 != 0 && (e->unkE0 & 1)) {
                e->unk80 = 5;
                e->unk7F = 4;
                e->unk5C = e->unk88->unk10;
                Obj_PlaySE_80055424(e, 0x78);
            } else {
                e->unk81 = 0;
                func_80057524(e, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(e, 0x79);
                e->unk5E = 2;
                e->unk96 = -0x5A;
                e->unk80 = 6;
                e->unkD6 = 0;
                e->unkD4 = 0;
                e->unkE0 &= ~1;
                e->unk7F = 1;
                e->unkE0 = (e->unkE0 & 0xFF3FFFFF) | 0x400000;
                e->unk5C = e->unk88->unk4;
                func_80052058(e, 0x8D);
            }
            Obj_TurnToward_8005687C(e, (s16)(D_800EC2A0_player.posX - e->unk24), (s16)(D_800EC2A0_player.posZ - e->unk2C), 0, 0x1000);
            return 1;
        }
        Obj_PlaySE_80055424(e, 0x60);
        return 1;
    }
    return 0;
}
