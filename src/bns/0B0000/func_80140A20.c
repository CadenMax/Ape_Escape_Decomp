#include "ctx.h"

typedef struct UnkStruct80144BE8 {
    u8 unk0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    s16 unk10;
} UnkStruct80144BE8;

extern UnkStruct80144BE8 D_80144BE8;

extern void func_8014092C(void);
extern void func_80140630(int);

void func_80140A20(void) {
    func_8014092C();
    D_80144BE8.unkC = 1;
    D_80144BE8.unk10 = 0;
    D_80144BE8.unkE = 0;
    func_80140630(0x32);
}
