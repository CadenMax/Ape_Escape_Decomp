#include "ctx.h"
#include "zako.h"

typedef struct Struct800E7890 {
    char unk00[0x10];
    s16 unk10;
} Struct800E7890;

extern void Zako_Kill_80051EB8(Zako *, s32);
extern Struct800E7890 D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];

// no callers: kills (func_80051EB8(o,0)) every active slot with flags bit 14 when arg0 != 0
s32 func_80058720(s32 arg0) {
    s32 i;
    u32 flags;

    if (arg0 == 0) {
        return 0;
    }
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        flags = D_800E6A20_zako[i].flags.w;
        if (((flags >> 4) & 1) && ((flags >> 14) & 1)) {
            Zako_Kill_80051EB8(&D_800E6A20_zako[i], 0);
        }
    }
    return 0;
}
