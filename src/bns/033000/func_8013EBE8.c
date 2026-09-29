#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 unk00[0x80];
    u8 unk80;
    u8 unk81;
    u8 unk82[0x62];
} Unk800E6A20;

typedef struct UnkArg {
    u8 unk00[0xCA];
    s8 unkCA;
} UnkArg;

extern Unk800E6A20 D_800E6A20_zako[];
extern void func_80051EB8(s32, s32);

s32 func_8013EBE8(s32 arg0, UnkArg *arg1) {
    Unk800E6A20 *p;

    p = &D_800E6A20_zako[arg1->unkCA];
    if (p->unk80 == 1 && p->unk81 != 0) {
        return 0;
    }
    func_80051EB8(arg0, 0);
    return 1;
}
