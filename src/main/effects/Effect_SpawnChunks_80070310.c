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
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
} Part;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
    s32 unk8;
} Params;

extern u16 D_800AE9D0_rand1;
extern Part D_800BB500_chunks[32];
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void func_80030200(Vec8 *, Vec8 *);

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
    n = prm->unk0;
    for (; i >= 0; i--, p++) {
        if (p->unk6 != 0) continue;
        p->unk6 = 2;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk1E = (D_800AE9D0_rand1 >> 7) & 0xFE;
        u = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = u;
        p->unk1F = (u >> 8) | 0x80;
        p->unk14 = 0;
        p->unk16 = 0;
        p->unk18 = 0;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        r = D_800AE9D0_rand1 >> 8;
        p->unk7 = (prm->unk2 * r + prm->unk3 * (0xFF - r)) >> 8;
        p->unk1C = ground - p->unk7 / 2;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->x = pos->vx + ((((D_800AE9D0_rand1 >> 8) - 0x80) * prm->unk1) >> 5);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        t = (((D_800AE9D0_rand1 >> 8) * prm->unk1) >> 5) + 0x80;
        p->y = pos->vy - t;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->z = pos->vz + ((((D_800AE9D0_rand1 >> 8) - 0x80) * prm->unk1) >> 5);
        v.vx = p->x - pos->vx;
        v.vy = (s16)(p->y + 0x80) - pos->vy;
        v.vz = p->z - pos->vz;
        func_80030200(&v, &v);
        p->unk8 = (u16)v.vx >> 7;
        p->unkA = v.vy >> 6;
        p->unk9 = (u16)v.vz >> 7;
        p->unkC = prm->unk4;
        p->unkE = prm->unk6;
        p->unk10 = prm->unk8;
        if (--n == 0) break;
    }
}
