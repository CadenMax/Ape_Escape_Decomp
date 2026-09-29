#include "ctx.h"

typedef struct Struct80055D48 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[6];
    u16 unk2C;
    s8 pad2E[0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u16 unk9A;
    s16 unk9C;
    u16 unk9E;
    s8 padA0[0x10];
    s16 unkB0;
} Struct80055D48;

typedef struct {
    u8 pad[0x24];
    s16 unk24;
    u8 pad2[0x6];
    s16 unk2C;
    u8 pad3[0x82];
    s16 unkB0;
} UnkStructArg0;

extern void func_80030200(s16 *);
extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void func_80055544(Struct80055D48 *arg0, s16 *arg1, s32 arg2, s16 arg3) {
    func_80030200(arg1);
    arg0->unk94 = (arg1[0] * arg2) >> 12;
    arg0->unk96 = (arg1[1] * arg2) >> 12;
    arg0->unk98 = (arg1[2] * arg2) >> 12;
    Obj_TurnToward_8005687C((UnkStructArg0 *)arg0, arg1[0], arg1[2], arg3, arg0->unkB0);
}
