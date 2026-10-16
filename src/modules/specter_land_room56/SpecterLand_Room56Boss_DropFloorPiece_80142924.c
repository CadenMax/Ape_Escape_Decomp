#include "ctx.h"
#include "room56boss.h"

extern Room56BossFloorPiece D_80145458_floorPieces[];
extern u16 D_800AE9D0_rand1;

void SpecterLand_Room56Boss_DropFloorPiece_80142924(s32 index) {
    Room56BossFloorPiece *e = &D_80145458_floorPieces[index];

    e->active = 1;
    e->rot[0] = 0;
    e->rot[1] = 0;
    e->rot[2] = 0;
    e->vel[0] = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 32;
    e->vel[1] = -(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 26;
    e->pos[0] = e->home[0];
    e->pos[1] = e->home[1];
    e->pos[2] = e->home[2];
    e->vel[2] = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 32;
    e->rotVel[0] = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
    e->rotVel[1] = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
    e->rotVel[2] = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
}
