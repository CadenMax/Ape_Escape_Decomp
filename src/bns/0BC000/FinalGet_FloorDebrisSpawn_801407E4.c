#include "ctx.h"
#include "finalget.h"

typedef struct UPos {
    /* 0x0 */ u16 x;
    /* 0x2 */ u16 y;
    /* 0x4 */ u16 z;
} UPos;

extern u16 D_800AE9D0_rand1;
extern FinalGetDebris D_801429C0_floorDebris[32];

extern s16 Ground_GetHeight_80043420(s16, s16, s16);

void FinalGet_FloorDebrisSpawn_801407E4(UPos *pos, s32 count) {
    s32 i;
    s16 groundY;
    u16 x;
    u16 y;
    u16 z;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    groundY = Ground_GetHeight_80043420((s16) pos->x, (s16) pos->y, (s16) pos->z);

    for (i = 0x1F; i >= 0; i--) {
        if (D_801429C0_floorDebris[i].life == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].life = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_801429C0_floorDebris[i].floor = groundY;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].x = x + (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].y = y - (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].z = z + (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].vx = ((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].vy = -((D_800AE9D0_rand1 >> 8) & 0x1F) - 0x18;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].vz = ((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            count--;
            if (count == 0) {
                return;
            }
        }
    }
}
