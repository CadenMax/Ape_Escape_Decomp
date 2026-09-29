#include "ctx.h"

typedef struct Struct80051F3C {
    char unk00[0xE0];
    u32 unkE0;
} Struct80051F3C;

typedef struct Struct800E7890 {
    char unk00[0x10];
    s16 unk10;
} Struct800E7890;

extern void func_80051EB8(Struct80051F3C *, s32);
extern Struct800E7890 D_800E7890_zakoCtl;
extern Struct80051F3C D_800E6A20_zako[];

s32 func_80058720(s32 arg0) {
    s32 i;
    u32 flags;

    if (arg0 == 0) {
        return 0;
    }
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        flags = D_800E6A20_zako[i].unkE0;
        if (((flags >> 4) & 1) && ((flags >> 14) & 1)) {
            func_80051EB8(&D_800E6A20_zako[i], 0);
        }
    }
    return 0;
}
