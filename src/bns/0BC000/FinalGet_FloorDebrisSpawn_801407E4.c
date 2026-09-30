#include "ctx.h"

typedef struct Particle {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s8 unk8;
    /* 0x9 */ s8 unk9;
    /* 0xA */ s8 unkA;
    /* 0xB */ u8 unkB;
} Particle;

typedef struct UPos {
    /* 0x0 */ u16 x;
    /* 0x2 */ u16 y;
    /* 0x4 */ u16 z;
} UPos;

extern u16 D_800AE9D0_rand1;
extern Particle D_801429C0_floorDebris[32];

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
        if (D_801429C0_floorDebris[i].unkB == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unkB = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_801429C0_floorDebris[i].unk6 = groundY;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unk0 = x + (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unk2 = y - (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unk4 = z + (((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unk8 = ((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unk9 = -((D_800AE9D0_rand1 >> 8) & 0x1F) - 0x18;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            D_801429C0_floorDebris[i].unkA = ((s32) (D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            count--;
            if (count == 0) {
                return;
            }
        }
    }
}
