#include "ctx.h"

typedef struct Struct80055E8C {
    u8 unk0[0x9A];
    s16 unk9A;
    u8 unk9C[0x2];
    s16 unk9E;
    u8 unkA0[0x6];
    s16 unkA6;
    u8 unkA8[0x2];
    s16 unkAA;
    u8 unkAC[0x33];
    u8 unkDF;
} Struct80055E8C;

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern void func_80055A08(Struct80055E8C *, s16);
extern s32 func_80055AC0(Struct80055E8C *, s16, s16, s16);

void func_80055E8C(Struct80055E8C *arg0, s16 arg1) {
    s16 x;
    s16 y;

    x = arg0->unk9A + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12);
    y = arg0->unk9E + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12);
    func_80055A08(arg0, arg0->unkDF);
    func_80055AC0(arg0, x, y, arg1);
}
