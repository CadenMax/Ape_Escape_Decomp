#include "ctx.h"
#include "zako.h"

extern s32 Zako_FindSlotByType_800569E4(s16 type, s16 active);

Zako *Zako_SpawnType_80056BE4(s16 type, s32 pos, s16 parent) {
    s16 slot;
    Zako *z;

    slot = Zako_FindSlotByType_800569E4(type, 0);
    if (slot == -1) {
        return 0;
    }

    z = &D_800E6A20_zako[slot];
    Zako_Respawn_80056B04(z, (Vec3i *)pos, parent);
    return z;
}
