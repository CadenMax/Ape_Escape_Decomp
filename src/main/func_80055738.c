#include "ctx.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Struct80055738 {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x16];
    s16 unkB0;
} Struct80055738;

extern void func_800A3820(void *, s32, s32);
extern void func_80055544(Struct80055738 *, s16 *, s32, s32);
extern void Obj_TurnToward_8005687C(Struct80055738 *, s16, s16, s32, s16);

s16 func_80055738(Struct80055738 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    Vec8 sp18;
    Vec8 sp20;

    func_800A3820(&sp20, 0, 8);
    sp20.unk0 = arg1 - arg0->unk24;
    sp20.unk2 = arg2 - arg0->unk28;
    sp20.unk4 = arg3 - arg0->unk2C;
    sp18 = sp20;
    if (((sp18.unk0 * sp18.unk0) + (sp18.unk2 * sp18.unk2) + (sp18.unk4 * sp18.unk4)) < (arg4 * arg4)) {
        arg0->unk94 = sp18.unk0;
        arg0->unk96 = sp18.unk2;
        arg0->unk98 = sp18.unk4;
        if ((sp18.unk0 != 0) || (sp18.unk4 != 0)) {
            Obj_TurnToward_8005687C(arg0, sp18.unk0, sp18.unk4, 0, arg0->unkB0);
        }
        return 1;
    }
    func_80055544(arg0, &sp18.unk0, arg4, 0);
    return 0;
}
