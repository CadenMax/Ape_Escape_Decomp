#include "ctx.h"
#include "player.h"

typedef struct SubStruct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x10 - 0x6];
    u16 unk10;
} SubStruct;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    u16 unk5C;
    s16 unk5E;
    u8 pad60[0x7F - 0x60];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x88 - 0x82];
    SubStruct *unk88;
    u8 pad8C[0x96 - 0x8C];
    s16 unk96;
    u8 pad98[0xD4 - 0x98];
    s16 unkD4;
    s16 unkD6;
    u8 padD8[0xE0 - 0xD8];
    s32 unkE0;
} Entity;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Vec3u;

extern Player D_800EC2A0_player;

extern s32 func_8014018C(void);
extern void *func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, Vec3u *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80057524(Entity *, s32, s32, s32, s32);
extern void func_80052058(Entity *, s32);
extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);

s32 func_80140298(Entity *arg0) {
    Vec3u sp18;
    Vec3u sp20;
    s32 temp;
    s32 temp2;

    if ((arg0->unk80 != 5) && (arg0->unk80 != 2) && (func_8014018C() != 0)) {
        func_800A3820(&sp20, 0, 8);
        sp20.x = arg0->unk24;
        sp20.y = arg0->unk28;
        sp20.z = arg0->unk2C;
        sp18 = sp20;
        Effect_Spawn_80069918(5, &sp18);
        Effect_Spawn_80069918(0x108, &sp18);
        temp = arg0->unk81;
        arg0->unk5E = 0;
        if (temp != 0) {
            temp2 = temp - 1;
            arg0->unk81 = temp2;
            if (((temp2 & 0xFF) != 0) && ((arg0->unkE0 & 1) != 0)) {
                arg0->unk80 = 5;
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88->unk10;
                Obj_PlaySE_80055424(arg0, 0x78);
            } else {
                arg0->unk81 = 0;
                func_80057524(arg0, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(arg0, 0x79);
                arg0->unk5E = 2;
                arg0->unk96 = -0x5A;
                arg0->unk80 = 6;
                arg0->unkD6 = 0;
                arg0->unkD4 = 0;
                arg0->unkE0 &= ~1;
                arg0->unk7F = 1;
                arg0->unkE0 = (arg0->unkE0 & 0xFF3FFFFF) | 0x400000;
                arg0->unk5C = arg0->unk88->unk4;
                func_80052058(arg0, 0x8D);
            }
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0x1000);
            return 1;
        }
        Obj_PlaySE_80055424(arg0, 0x60);
        return 1;
    }
    return 0;
}
