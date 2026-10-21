#include "ctx.h"
#include "room56boss.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Vec3u;

extern Room56BossZap D_801451D8_zaps[16];
extern u8 D_800B1C70_boltStripTex[];
extern void Effect_DrawStrip_8006F430(Vec3u *, s32, u8 *, s32);

void SpecterLand_Room56Boss_DrawZaps_8013E564(void) {
    Vec3u buf[9];
    SVECTOR a;
    SVECTOR b;
    Room56BossZap *e;
    Vec3u *p;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 span;
    s32 rx;
    s32 ry;
    s32 rz;
    u16 seed;

    i = 15;
    e = D_801451D8_zaps;
    span = 7;

    for (; i >= 0; i--, e++) {
        if (e->count != 0) {
            seed = e->seed;
            b = *e->to;
            a = e->from;
            p = buf;
            for (j = e->count; j > 0; p++, j--) {
                k = j - 1;
                m = span - k;
                p->x = (a.vx * k + b.vx * m) / 7;
                p->y = (a.vy * k + b.vy * m) / 7;
                p->z = (a.vz * k + b.vz * m) / 7;

                if (j >= 2 && j < e->count) {
                    seed = seed * 5 + 1;
                    rx = ((s16)seed >> 8) - 0x80;
                    seed = seed * 5 + 1;
                    ry = ((s16)seed >> 8) - 0x80;
                    seed = seed * 5 + 1;
                    rz = ((s16)seed >> 8) - 0x80;
                    p->x += rx / 2;
                    p->y += ry / 2;
                    p->z += rz / 2;
                }
            }

            Effect_DrawStrip_8006F430(buf, e->count, D_800B1C70_boltStripTex, 10);
            e->count = e->count - 1;
        }
    }
}
