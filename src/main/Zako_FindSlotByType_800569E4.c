#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad00[0x10];
    s16 count;
} Manager;

extern Manager D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];
extern u16 D_800AE9D2_rand2;

s32 Zako_FindSlotByType_800569E4(s16 type, s16 arg1) {
    s32 count;
    s32 idx;
    u16 r;
    Zako *z;

    if (D_800E7890_zakoCtl.count == 0) {
        return -1;
    }
    count = D_800E7890_zakoCtl.count;
    r = (u16)(D_800AE9D2_rand2 * 5 + 1);
    idx = (r >> 8) % count;
    D_800AE9D2_rand2 = r;
    while (count > 0) {
        z = &D_800E6A20_zako[idx];
        if ((z->type == type) && (((z->flags.w >> 4) & 1) == arg1)) {
            return idx;
        }
        count--;
        idx = (idx + 1) % D_800E7890_zakoCtl.count;
    }
    return -1;
}
