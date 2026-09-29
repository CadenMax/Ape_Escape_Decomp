#include "ctx.h"

typedef struct {
    u8 pad[0x24];
    s16 unk24;
    u8 pad2[0x6];
    s16 unk2C;
} UnkStruct_800EC2A0;

typedef struct {
    u8 pad[0x24];
    s16 unk24;
    u8 pad2[0x6];
    s16 unk2C;
    u8 pad3[0x82];
    s16 unkB0;
} UnkStructArg0;

extern UnkStruct_800EC2A0 D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void func_8005698C(UnkStructArg0 *arg0) {
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, arg0->unkB0);
}
