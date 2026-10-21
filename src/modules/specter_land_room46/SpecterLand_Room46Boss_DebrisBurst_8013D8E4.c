#include "ctx.h"
#include "room46boss.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Pos;

extern u16 D_800AE9D0_rand1;
extern Room46BossDebris D_80142368_debris[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void SpecterLand_Room46Boss_DebrisBurst_8013D8E4(Pos *pos) {
    s32 i;
    Room46BossDebris *p;
    u16 x;
    u16 y;
    u16 z;

    x = pos->x;
    y = pos->y;
    z = pos->z;

    for (i = 0x4F; i >= 0; i--) {
        p = &D_80142368_debris[i];
        p->life = ((RND() >> 8) & 0x1F) + 0x28;
        p->x = x + (((RND() >> 8) - 0x80) * 2);
        p->y = y - (((RND() >> 8) - 0x80) * 2);
        p->z = z + (((RND() >> 8) - 0x80) * 2);
        p->vx = ((s32)((RND() >> 8) - 0x80)) / 2;
        p->vy = -((RND() >> 8) & 0x3F) - 0x20;
        p->vz = ((s32)((RND() >> 8) - 0x80)) / 2;
    }
}
