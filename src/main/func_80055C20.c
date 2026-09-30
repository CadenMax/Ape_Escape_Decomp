#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad[0x24];
    s16 unk24;
    u8 pad2[0x6];
    s16 unk2C;
    u8 pad3[0x82];
    s16 unkB0;
} UnkStructArg0;

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void func_80056220(UnkStructArg0 *arg0, s16 arg1);

void func_80055C20(UnkStructArg0 *arg0, s16 arg1) {
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, arg0->unkB0);
    func_80056220(arg0, arg1);
}
