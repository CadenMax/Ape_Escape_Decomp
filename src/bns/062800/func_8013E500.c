#include "ctx.h"
#include "player.h"

typedef struct AnimData {
    u16 unk0;
    u16 unk2;
} AnimData;

typedef struct Entity {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    u16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    s32 unk78;
    char pad7C[3];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    AnimData *unk88;
    char pad8C[0xB0 - 0x8C];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Entity;

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Entity *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8013E384(Entity *, s32, s32);
extern s32 func_8013E334(Entity *);

s32 func_8013E500(Entity *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    s32 temp_a0;
    s32 temp_v1;

    if (((s32) arg0->unk5C < (s32) (arg0->unk88[arg0->unk7F].unk0 + arg1)) || (arg1 == 0)) {
        Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->unk24),
                      (s16) (D_800EC2A0_player.posZ - arg0->unk2C), 0, (s32) arg0->unkB0);
    }
    temp_a0 = arg0->unk88[arg0->unk7F].unk0;
    temp_v1 = arg0->unk5C;
    temp_v0 = temp_a0 + arg2;
    if (temp_v1 == temp_v0) {
        Obj_PlaySE_80055424(arg0, arg4);
        return 0;
    }
    if (temp_v0 < temp_v1) {
        if (temp_v1 < (temp_a0 + arg3)) {
            func_8013E384(arg0, arg0->unk78, arg0->unk74);
        }
        if ((s32) arg0->unk5C == (s32) (arg0->unk88[arg0->unk7F].unk0 + arg3)) {
            if (func_8013E334(arg0) != 0) {
                arg0->unkE0 |= 1;
            }
        }
        return 1;
    }
    return 0;
}
