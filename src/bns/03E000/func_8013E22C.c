#include "ctx.h"

typedef struct EntB {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
    u8 pad66[0x46];
    s16 unkAC;
    u8 padAE[0x32];
    s32 unkE0;
} EntB;

extern s32 D_80141408;
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void func_8013E22C(EntB *arg0, EntB *arg1) {
    s32 var_v0;
    s32 var_v1;
    s32 temp;

    if (((u32) arg0->unkE0 >> 0x13) & 1) {
        var_v1 = arg1->unkAC + D_80141408;
    } else {
        temp = D_80141408;
        temp -= 0x1000;
        var_v1 = arg1->unkAC - temp;
    }
    var_v0 = var_v1;
    if (var_v1 < 0) {
        var_v0 = var_v1 + 0xFFF;
    }
    *(volatile s16 *)&arg0->unkAC = (s16)(var_v1 - ((var_v0 >> 0xC) << 0xC));
    arg0->unk60 = func_8002FC40(arg0->unkAC);
    arg0->unk64 = func_8002FB70(arg0->unkAC);
}
