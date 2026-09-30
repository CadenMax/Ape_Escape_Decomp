#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad[0x24];
    s16 unk24;
    u8 pad2[0x6];
    s16 unk2C;
    u8 pad3[0x66];
    s16 unk94;
    u8 pad4[0x2];
    s16 unk98;
    u8 pad5[0x16];
    s16 unkB0;
} UnkStructArg0;

typedef struct {
    u8 pad[0x5C];
    u16 unk5C;
} Struct80053BF8;

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void func_80056220(UnkStructArg0 *arg0, s16 arg1);
extern s32 func_80055390(UnkStructArg0 *arg0, s32 arg1);
extern void func_80055694(Struct80053BF8 *a0, s32 a1, s32 a2);

s32 func_80055C9C(UnkStructArg0 *arg0, s16 arg1) {
    Obj_TurnToward_8005687C(arg0, arg0->unk24 - D_800EC2A0_player.posX, arg0->unk2C - D_800EC2A0_player.posZ, 0, arg0->unkB0);
    func_80056220(arg0, arg1);
    if (func_80055390(arg0, 0) != 0) {
        func_80055694((Struct80053BF8 *)arg0, arg1, 0);
        return 0;
    }
    return 1;
}
