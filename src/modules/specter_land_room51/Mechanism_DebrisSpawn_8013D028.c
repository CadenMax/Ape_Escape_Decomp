#include "ctx.h"

typedef struct {
    s16 x;                              // spawn position x
    s16 y;                              // spawn position y
    s16 z;                              // spawn position z
    s16 unk6;
} Struct8013D6B8;

typedef struct {
    s16 x;                              // position x (Debris.x)
    s16 y;                              // position y (Debris.y)
    s16 z;                              // position z (Debris.z)
    s16 floor;                          // ground height it bounces on (Debris.floor)
    s8 vx;                              // x step (Debris.vx)
    s8 vy;                              // y step (Debris.vy)
    s8 vz;                              // z step (Debris.vz)
    u8 life;                            // frames left, 0 = free (Debris.life)
} Struct8013FAD0;

extern u16 D_800AE9D0_rand1;
extern Struct8013FAD0 D_8013FAD0_debris[];
extern s16 Ground_GetHeight_80043420(s16, s16, s16);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void Mechanism_DebrisSpawn_8013D028(Struct8013D6B8 *pos, s32 count) {
    u16 x;
    u16 y;
    u16 z;
    s16 groundY;
    s32 i;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);

    for (i = 15; i >= 0; i--) {
        if (D_8013FAD0_debris[i].life == 0) {
            D_8013FAD0_debris[i].life = ((RAND() >> 8) & 0x1F) + 0x28;
            D_8013FAD0_debris[i].floor = groundY;
            D_8013FAD0_debris[i].x = x + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].y = y - (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].z = z + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].vx = ((s32) (RAND() >> 8) - 0x80) / 8;
            D_8013FAD0_debris[i].vy = -((RAND() >> 8) & 0x1F) - 0x18;
            D_8013FAD0_debris[i].vz = ((s32) (RAND() >> 8) - 0x80) / 8;

            if (--count == 0) {
                break;
            }
        }
    }
}
