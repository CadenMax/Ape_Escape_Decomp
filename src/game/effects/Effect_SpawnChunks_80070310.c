#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 life;                            // 0x06 bounces left, 0 = free
    u8 scale;                           // 0x07 size (<< 6 into the matrix scale)
    u8 dx;                              // 0x08 x velocity
    u8 dz;                              // 0x09 z velocity
    s16 vy;                             // 0x0A y velocity
    u16 clut;                           // 0x0C
    u16 tpage;                          // 0x0E
    s32 uv;                             // 0x10 u, v, du, dv bytes
    s16 rotX;                           // 0x14 rot.vx
    s16 rotY;                           // 0x16 rot.vy
    s16 rotZ;                           // 0x18 rot.vz
    s16 unk1A;
    s16 floorY;                         // 0x1C
    u8 drz;                             // 0x1E rot.vz step
    u8 drx;                             // 0x1F rot.vx/vy step
} Part;

typedef struct {
    u8 count;                           // 0x00 chunks to spawn
    u8 spread;                          // 0x01 scale of the random offset of each chunk from pos
    u8 scaleA;                          // 0x02 one end of the random size range
    u8 scaleB;                          // 0x03 other end of the random size range
    u16 clut;                           // 0x04
    u16 tpage;                          // 0x06
    s32 uv;                             // 0x08 u, v, du, dv
} Params;

extern u16 D_800AE9D0_rand1;
extern Part D_800BB500_chunks[32];
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void VectorNormalSS(Vec8 *, Vec8 *);

void Effect_SpawnChunks_80070310(Vec8 *pos, Params *prm) {
    Vec8 v;
    s32 i;
    Part *p;
    s32 ground;
    s32 n;
    s32 r;
    u32 u;
    s32 t;
    u8 b;

    i = 31;
    ground = Ground_GetHeight_80043420(pos->vx, pos->vy, pos->vz);
    p = D_800BB500_chunks;
    n = prm->count;

    for (; i >= 0; i--, p++) {
        if (p->life != 0) continue;
        p->life = 2;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->drz = (D_800AE9D0_rand1 >> 7) & 0xFE;
        u = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = u;
        p->drx = (u >> 8) | 0x80;
        p->rotX = 0;
        p->rotY = 0;
        p->rotZ = 0;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        r = D_800AE9D0_rand1 >> 8;
        p->scale = (prm->scaleA * r + prm->scaleB * (0xFF - r)) >> 8;
        p->floorY = ground - p->scale / 2;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->x = pos->vx + ((((D_800AE9D0_rand1 >> 8) - 0x80) * prm->spread) >> 5);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        t = (((D_800AE9D0_rand1 >> 8) * prm->spread) >> 5) + 0x80;
        p->y = pos->vy - t;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->z = pos->vz + ((((D_800AE9D0_rand1 >> 8) - 0x80) * prm->spread) >> 5);
        v.vx = p->x - pos->vx;
        v.vy = (s16)(p->y + 0x80) - pos->vy;
        v.vz = p->z - pos->vz;
        VectorNormalSS(&v, &v);
        p->dx = (u16)v.vx >> 7;
        p->vy = v.vy >> 6;
        p->dz = (u16)v.vz >> 7;
        p->clut = prm->clut;
        p->tpage = prm->tpage;
        p->uv = prm->uv;

        if (--n == 0) break;
    }
}
