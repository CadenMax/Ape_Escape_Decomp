#include "ctx.h"
#include "zako.h"

extern void Zako_Kill_80051EB8(Zako *, s32);
extern ZakoCtl D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];

// // No callers: when enable != 0 kills (Zako_Kill(o, 0)) every active slot with flags.hasColl (bit 14)
s32 Zako_KillAllWithCollider_80058720(s32 enable) {
    s32 i;
    u32 flags;

    if (enable == 0) {
        return 0;
    }
    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        flags = D_800E6A20_zako[i].flags.w;
        if (((flags >> 4) & 1) && ((flags >> 14) & 1)) {
            Zako_Kill_80051EB8(&D_800E6A20_zako[i], 0);
        }
    }
    return 0;
}
