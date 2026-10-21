#include "ctx.h"
#include "zako.h"

extern ZakoCtl D_800E7890_zakoCtl;

s32 Zako_FindEntryByType_80052008(s32 type) {
    s32 i;
    ZakoSpawn *e;

    e = D_800E7890_zakoCtl.spawns;

    for (i = 0; i < D_800E7890_zakoCtl.spawnCount; i++) {
        if (e[i].type == type) {
            return i;
        }
    }

    return -1;
}
