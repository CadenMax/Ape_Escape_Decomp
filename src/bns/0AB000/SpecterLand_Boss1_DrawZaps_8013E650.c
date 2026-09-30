#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Vec3u;

typedef struct {
    Vec3s vec;
    Vec3s *pts;
    u8 padC[0x10];
    u8 count;
    u8 unk_D;
    u16 seed;
    u8 pad20[4];
} Ribbon;

extern Ribbon D_80140AB8_zaps[16];
extern u8 D_800B1C70_boltStripTex[];
extern void Effect_DrawStrip_8006F430(Vec3u *, s32, u8 *, s32);

void SpecterLand_Boss1_DrawZaps_8013E650(void) {
    Vec3u buf[9];
    Vec3s a;
    Vec3s b;
    Ribbon *e;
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
    e = D_80140AB8_zaps;
    span = 7;
    for (; i >= 0; i--, e++) {
        if (e->count != 0) {
            seed = e->seed;
            b = *e->pts;
            a = e->vec;
            p = buf;
            for (j = e->count; j > 0; p++, j--) {
                k = j - 1;
                m = span - k;
                p->x = (a.x * k + b.x * m) / 7;
                p->y = (a.y * k + b.y * m) / 7;
                p->z = (a.z * k + b.z * m) / 7;
                {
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
            Effect_DrawStrip_8006F430(buf, e->count, D_800B1C70_boltStripTex, 8);
            e->count = e->count - 1;
        }
    }
}
