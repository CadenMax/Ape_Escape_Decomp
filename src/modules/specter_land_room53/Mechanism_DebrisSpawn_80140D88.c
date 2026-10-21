#include "ctx.h"
#include "room53boss.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4sT;

extern Room53BossDebris D_80141880_debris[16];
extern u16 D_800AE9D0_rand1;
extern s16 Ground_GetHeight_80043420(s16 x, s16 y, s16 z);

#define RND ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8)

void Mechanism_DebrisSpawn_80140D88(Vec4sT *p, s32 n) {
    s32 i;
    s32 count;
    s16 groundY;
    u16 x;
    u16 y;
    u16 z;

    count = n;
    x = p->x;
    y = p->y;
    z = p->z;
    groundY = Ground_GetHeight_80043420(p->x, p->y, p->z);

    for (i = 15; i >= 0; i--) {
        if (D_80141880_debris[i].life == 0) {
            D_80141880_debris[i].life = (RND & 0x1F) + 0x28;
            D_80141880_debris[i].floor = groundY;
            D_80141880_debris[i].x = x + ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].y = y - ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].z = z + ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].vx = (s8)((s32)(RND - 0x80) / 8);
            D_80141880_debris[i].vy = (s8)(-(RND & 0x1F) - 0x18);
            D_80141880_debris[i].vz = (s8)((s32)(RND - 0x80) / 8);

            if (--count == 0) {
                break;
            }
        }
    }
}
