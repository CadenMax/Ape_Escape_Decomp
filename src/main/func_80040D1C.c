#include "ctx.h"

typedef struct UnkStruct80040D1C {
    u8 pad00[0xF2];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x12C - 0xF6];
    s32 unk12C;
    s32 unk130;
    s32 unk134;
} UnkStruct80040D1C;

extern UnkStruct80040D1C *D_800B4DC8;

extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern void func_80040BFC(VECTOR *arg0, VECTOR *arg1);

void func_80040D1C(s16 arg0) {
    VECTOR sp10;
    VECTOR sp20;

    func_80034F18(D_800B4DC8->unkF2, &sp10);
    if (arg0 != 0) {
        sp20.vx = D_800B4DC8->unk12C;
        sp20.vy = D_800B4DC8->unk130;
        sp20.vz = D_800B4DC8->unk134;
    } else {
        func_80034F18(D_800B4DC8->unkF4, &sp20);
    }
    func_80040BFC(&sp10, &sp20);
}
