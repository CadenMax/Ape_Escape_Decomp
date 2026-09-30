#include "ctx.h"

typedef struct Entry {
    s16 unk0, unk2;
    s16 x, y, z;
    u8 active, unkB;
    s16 dx, dy, dz, unk12;
    s16 rx, ry, rz, unk1A;
    s16 vx, vy, vz, unk22;
    s16 sx, sy, sz, unk2A;
} Entry;

extern Entry D_80145458_floorPieces[];
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss2_DropFloorPiece_80142924(s32 index) {
    Entry *e = &D_80145458_floorPieces[index];

    e->active = 1;
    e->rx = 0;
    e->ry = 0;
    e->rz = 0;
    e->dx = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 32;
    e->dy = -(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 26;
    e->x = e->sx;
    e->y = e->sy;
    e->z = e->sz;
    e->dz = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 63) - 32;
    e->vx = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
    e->vy = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
    e->vz = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9;
}
