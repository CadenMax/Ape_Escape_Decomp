#include "ctx.h"

typedef struct {
    s16 x;                              // position
    s16 y;                              // position
    s16 z;                              // position
    u8 life;                            // 0x06 frames left (12-15), 0 = free
    u8 unk7;
} Struct800F4F50;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} UnkVec;

extern Struct800F4F50 D_800F4F50_waterGlows[8];
extern u16 D_800AE9D0_rand1;

// Places a water-glow quad (life 12-15) in a free D_800F4F50_waterGlows slot (was SpawnRipple: in game the quad is a soft glow patch, not a ring). Called by the water effects Player_UpdateWaterEffects_8006BA8C, the boat Boat_UpdateSplashes_8006C018 and bns Mechanism_FallingFloorUpdate.
void Effect_SpawnWaterGlow_8006EF68(UnkVec *pos) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_800F4F50_waterGlows[i].life == 0) {
            D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
            D_800F4F50_waterGlows[i].life = ((D_800AE9D0_rand1 >> 8) & 3) + 12;
            D_800F4F50_waterGlows[i].x = pos->x;
            D_800F4F50_waterGlows[i].y = pos->y;
            D_800F4F50_waterGlows[i].z = pos->z;
            return;
        }
    }
}
