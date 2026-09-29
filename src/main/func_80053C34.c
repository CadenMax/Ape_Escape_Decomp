#include "ctx.h"

typedef struct Struct80053C34Sub {
    char unk00[0x24];
    s16 unk24;
} Struct80053C34Sub;

typedef struct Struct80053C34 {
    char unk00[0x50];
    u32 unk50;
    char unk54[0x8F - 0x54];
    u8 unk8F;
    char unk90[0xA8 - 0x90];
    s16 unkA8;
} Struct80053C34;

extern Struct80053C34Sub *func_800721D0(s32 arg0);
extern void func_80052600(Struct80053C34 *);
extern void func_80052884(Struct80053C34 *);
extern void func_8005746C(Struct80053C34 *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Struct80053C34 *, s32);

s32 func_80053C34(Struct80053C34 *arg0) {
    if ((arg0->unk50 >> 28) == 0xB) {
        if ((func_800721D0((u16) arg0->unk50 & 0xFFF)->unk24 & 0xFF00) == 0x800) {
            func_80052600(arg0);
            func_80052884(arg0);
            return 1;
        }
        func_8005746C(arg0, 0, 0x72, 0);
        Obj_PlaySE_80055424(arg0, 0x67);
        arg0->unkA8 = -0x140;
        arg0->unk8F++;
        return 0;
    }
    return 0;
}
