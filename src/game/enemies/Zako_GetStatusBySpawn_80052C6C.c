#include "ctx.h"
#include "zako.h"

extern s8 D_800E7870_zakoSpawnSlots[];
extern Zako D_800E6A20_zako[];

u16 Zako_GetStatusBySpawn_80052C6C(s16 spawn) {
    s32 idx;

    idx = D_800E7870_zakoSpawnSlots[spawn];
    if (idx == -1) {
        return 0;
    }

    return D_800E6A20_zako[idx].status;
}
