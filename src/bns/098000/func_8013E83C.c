#include "ctx.h"

typedef struct Unk8013E83C {
    u8 unk00[0xCB];
    s8 unkCB;
} Unk8013E83C;

extern void func_80056BE4(s32 arg0, s32 arg1, s32 arg2);

void func_8013E83C(Unk8013E83C *arg0) {
    func_80056BE4(0x39, 0, arg0->unkCB);
}
