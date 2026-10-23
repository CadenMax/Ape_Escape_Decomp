// effect_ring_part2.c: the second part of effect_ring.c: spawning rings from a template and spawning
// chunks, 0x80070190-0x800705C0, Effect_SpawnRingsStep .. Effect_SpawnChunks in address order. The link
// layout shows one original file from Effect_DrawRing at 0x8006FA70 to Effect_UpdateDebris
// (0x8006FA70-0x800715F4; nop padding on both sides: 1 word after Effect_DrawStrip, 3 before
// MessageObj_ClearAll at 0x80071600; its data D_800B1C90_rotX90Matrix .. and bss D_800BAFC0_rings .. start
// on 16-byte boundaries; a weak data hint of a second file at Effect_SpawnChunks or Effect_UpdateChunks
// decides nothing); it is split in four only because no single setting of this build reproduces all of it:
// Effect_DrawRing and Effect_UpdateChunks need GNU as with -mhard-float (the loop-invariant hoisting pin),
// Effect_SpawnRingsStep needs MASPSX and Effect_UpdateZigzags MASPSX with -mhard-float. This part builds
// with 2.8.1 -O2 -G0 and MASPSX.
#include "ctx.h"

// A 4 x s16 position, copied whole.
typedef struct Vec4s16 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4s16;

// A ring effect of D_800BAFC0_rings as Effect_SpawnRingsStep_80070190 copies a template into it (0x54 bytes).
typedef struct RingCopy {
    Vec4s16 pos;
    u8 pad8[0x18];
    MATRIX m;
    u8 pad40[0xE];
    u8 delay;                           // 0x4E start delay base + i*step
    u8 pad4F[5];
} RingCopy;

// A chunk of D_800BB500_chunks.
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
} Chunk;

// The chunk parameters Effect_SpawnChunks_80070310 is given.
typedef struct {
    u8 count;                           // 0x00 chunks to spawn
    u8 spread;                          // 0x01 scale of the random offset of each chunk from pos
    u8 scaleA;                          // 0x02 one end of the random size range
    u8 scaleB;                          // 0x03 other end of the random size range
    u16 clut;                           // 0x04
    u16 tpage;                          // 0x06
    s32 uv;                             // 0x08 u, v, du, dv
} ChunkParams;

extern MATRIX D_800B1C90_rotX90Matrix;
extern u16 D_800AE9D0_rand1;
extern Chunk D_800BB500_chunks[32];

extern RingCopy *Effect_AllocRing_8006FEDC(void);
extern void Matrix_FromDir_8001486C(Vec4s16 *, MATRIX *);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

// Copies template tmpl n times into the 16-slot D_800BAFC0_rings effect ring (Effect_AllocRing_8006FEDC) at pos, rotated by rot (if 0, by D_800B1C90_rotX90Matrix: rotated 90 deg about X, which lays the ring flat), with start delays base + i*step in +0x4E. Those entries can register type-0x10 collision shapes (Effect_UpdateRings_8006FF48).
void Effect_SpawnRingsStep_80070190(Vec4s16 *pos, RingCopy *tmpl, s32 n, s32 base, s32 step, Vec4s16 *rot) {
    MATRIX local;
    MATRIX *m;
    RingCopy *p;

    if (rot != 0) {
        m = &local;
        Matrix_FromDir_8001486C(rot, m);
    } else {
        m = &D_800B1C90_rotX90Matrix;
    }
    while (n > 0) {
        s32 t;
        p = Effect_AllocRing_8006FEDC();
        *p = *tmpl;
        t = n - 1;
        p->pos = *pos;
        p->delay = base + t * step;
        p->m = *m;
        n = t;
    }
}

// Effect_SpawnRingsStep_80070190 with step 6: spawns n copies of a ring template. Composite effect command 0x32 (Effect_SpawnFrom) and the rest of its 152 call sites in 82 files.
void Effect_SpawnRings_800702E4(Vec4s16 *a0, RingCopy *a1, s32 a2, s32 a3, Vec4s16 *a4)
{
    Effect_SpawnRingsStep_80070190(a0, a1, a2, a3, 6, a4);
}

void Effect_SpawnChunks_80070310(SVECTOR *pos, ChunkParams *prm) {
    SVECTOR v;
    s32 i;
    Chunk *p;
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
