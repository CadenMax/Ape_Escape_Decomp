#include "ctx.h"
#include "zako.h"

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern s8 D_800E7870_zakoSpawnSlots[];
extern Zako D_800E6A20_zako[];

s32 Zako_GetHomeBySpawn_80052D24(s32 arg0, Vec3s32 *arg1) {
    s32 idx;

    idx = D_800E7870_zakoSpawnSlots[arg0];
    if (idx == -1) {
        return 0;
    }
    arg1->x = D_800E6A20_zako[idx].homeX;
    arg1->y = D_800E6A20_zako[idx].homeY;
    arg1->z = D_800E6A20_zako[idx].homeZ;
    return 1;
}
