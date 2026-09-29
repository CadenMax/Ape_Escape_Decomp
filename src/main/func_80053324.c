#include "ctx.h"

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

extern void func_80055DE0(UnkStructArg0 *arg0, s32 arg1, s32 arg2);
extern s16 func_80056364(UnkStructArg0 *arg0, s32 arg1);
extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void func_80053324(UnkStructArg0 *arg0) {
    s32 x, y;

    func_80055DE0(arg0, 8, 0);
    if (func_80056364(arg0, 0x40) == 0) {
        x = arg0->unk94;
        y = arg0->unk98;
        arg0->unk94 = -x;
        arg0->unk98 = -y;
        Obj_TurnToward_8005687C(arg0, arg0->unk94, -y, 0, arg0->unkB0);
    }
}
