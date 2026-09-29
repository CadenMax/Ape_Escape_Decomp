#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad1[0x6];
    u16 unk2C;
    u8 pad2[0x2E];
    s16 unk5C;
    u8 pad3[0x20];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad4[0x7];
    struct Unk88 *unk88;
    u8 pad5[0x8];
    s16 unk94;
    u16 unk96;
    s16 unk98;
    u8 pad6[0xE];
    s16 unkA8;
    u8 pad7[0x4];
    s16 unkAE;
    s16 unkB0;
    u8 pad8[0x2E];
    s32 unkE0;
} UnkStructArg0;

extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void func_80056220(UnkStructArg0 *arg0, s16 arg1);

s32 func_80055AC0(UnkStructArg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 dx;
    s16 dy;

    dx = arg1 - arg0->unk24;
    dy = arg2 - arg0->unk2C;
    Obj_TurnToward_8005687C(arg0, dx, dy, 0, arg0->unkB0);
    if (((dx * dx) + (dy * dy)) < (arg3 * arg3)) {
        arg0->unk94 = dx;
        arg0->unk98 = dy;
        if ((dx != 0) || (dy != 0)) {
            if (arg0->unkAE < 3) {
                arg0->unkAE = 0;
            }
        }
        return 1;
    }
    func_80056220(arg0, arg3);
    return 0;
}
