#include "ctx.h"
#include "zako.h"

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern s8 D_800E7870_zakoSpawnSlots[];
extern Zako D_800E6A20_zako[];

s32 Zako_GetHomeBySpawn_80052D24(s32 spawn, Vec3s32 *out) {
    s32 idx;

    idx = D_800E7870_zakoSpawnSlots[spawn];
    if (idx == -1) {
        return 0;
    }

    out->x = D_800E6A20_zako[idx].homeX;
    out->y = D_800E6A20_zako[idx].homeY;
    out->z = D_800E6A20_zako[idx].homeZ;
    return 1;
}
