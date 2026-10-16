#include "ctx.h"

typedef struct {
    s16 x;                              // debris position
    s16 y;                              // debris position y
    s16 z;                              // debris position z
    s16 floor;                          // ground height the piece bounces on
    s8 vx;                              // x velocity (s8)
    s8 vy;                              // y velocity (s8)
    s8 vz;                              // z velocity (s8)
    u8 life;                            // frames left, 0 = free slot
} Struct80144590;

typedef struct {
    s16 x;                              // spawn position x
    s16 y;                              // spawn position y
    s16 z;                              // spawn position z
    s16 unk6;
} Struct8013D6B8;

extern u16 D_800AE9D0_rand1;
extern Struct80144590 D_80144590_debris[];
extern s16 Ground_GetHeight_80043420(s16, s16, s16);

void SpecterLand_AddDebris_8013D028(Struct8013D6B8 *pos, s32 n) {
    s32 i;
    s32 count;
    u16 x;
    u16 y;
    u16 z;
    s16 groundY;

    count = n;
    x = pos->x;
    y = pos->y;
    z = pos->z;
    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);

    for (i = 15; i >= 0; i--) {
        if (D_80144590_debris[i].life == 0) {
            D_80144590_debris[i].life = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) + 0x28;
            D_80144590_debris[i].floor = groundY;
            D_80144590_debris[i].x = x + ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].y = y - ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].z = z + ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].vx = (s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 8;
            D_80144590_debris[i].vy = -((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F)) - 0x18;
            D_80144590_debris[i].vz = (s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 8;
            count--;
            if (count == 0) {
                break;
            }
        }
    }
}
