#include "ctx.h"

typedef struct Struct80056258 {
    u8 unk0[0x24];
    s32 unk24;
    u8 unk28[0x4];
    s32 unk2C;
    u8 unk30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x44];
    s16 unkAA;
    s16 unkAC;
    u8 unkAE[0x32];
    u32 unkE0;
} Struct80056258;

extern void func_80055A08(Struct80056258 *, s16);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_80056258(Struct80056258 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    func_80055A08(arg0, arg4);
    arg0->unk24 = arg1 + ((func_8002FC40(arg0->unkAA) * arg3) >> 12);
    arg0->unk2C = arg2 + ((func_8002FB70(arg0->unkAA) * arg3) >> 12);
    if ((arg0->unkE0 >> 19) & 1) {
        arg0->unkAC = (arg0->unkAA + 0xC00) % 0x1000;
    } else {
        arg0->unkAC = (arg0->unkAA + 0x400) % 0x1000;
    }
    arg0->unk60 = func_8002FC40(arg0->unkAC);
    arg0->unk64 = func_8002FB70(arg0->unkAC);
}
