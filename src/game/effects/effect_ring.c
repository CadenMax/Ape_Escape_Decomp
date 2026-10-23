// effect_ring.c: rings, chunks, zigzags and debris: drawing a ring, the ring pool's clear, allocation and
// update, spawning rings from a template, spawning, updating and drawing the chunks, the zigzag pool's
// clear, spawn and update, and the debris pool's clear, spawn and update, 0x8006FA70-0x800715F4,
// Effect_DrawRing .. Effect_UpdateDebris in address order. One of the developers' original files,
// recovered from the link layout (nop padding on both sides: 1 word after Effect_DrawStrip, 3 before
// MessageObj_ClearAll at 0x80071600; its data D_800B1C90_rotX90Matrix .. and bss D_800BAFC0_rings .. start
// on 16-byte boundaries; a weak data hint of a second file at Effect_SpawnChunks or Effect_UpdateChunks
// decides nothing). It builds in three parts, because no single setting of this build reproduces all of
// it: Effect_DrawRing .. Effect_UpdateRings and Effect_UpdateChunks .. Effect_SpawnZigzag need GNU as with
// -mhard-float (the loop-invariant hoisting pin), Effect_SpawnRingsStep .. Effect_SpawnChunks MASPSX with
// the default register count, and Effect_UpdateZigzags .. Effect_UpdateDebris MASPSX with -mhard-float
// (all 2.8.1 -O2 -G0).
#include "ctx.h"
#include "game.h"
#include "roommodel.h"

// An ordering table entry.
typedef struct {
    u32 addr:24;
    u32 len:8;
} OtTag;

// A POLY_FT4 packet.
typedef struct {
    OtTag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

// A ring effect as Effect_DrawRing_8006FA70 reads it (RingEffect's draw fields and its matrix).
typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 r1Z;                            // 0x08 local z of every r1-radius vertex (r2 vertices get z 0)
    s16 cx;
    s16 cy;
    u8 n;
    u8 padF;
    s16 r1;
    s16 r2;
    s16 angle;
    u16 clut;
    u8 u0;
    u8 v0;
    u8 du;
    u8 dv;
    u32 color;
    MATRIX m;
} RingShape;

// Effect_DrawRing_8006FA70's scratchpad work area.
typedef struct {
    s32 otz[33];
    s32 sxy[33][2];
    MATRIX m;
    SVECTOR v[2];
} RingScratch;

// A ring's collision shape (CollisionShape's layout, include/collision.h).
typedef struct RingCollisionShape {
    s32 x;                              // 0x00 (CollisionShape.x)
    s32 y;                              // 0x04 (CollisionShape.y)
    s32 z;                              // 0x08 (CollisionShape.z)
    u8 padC[0x20 - 0xC];
    s16 radius;                         // 0x20 (CollisionShape.radius)
    s16 height;                         // 0x22 (CollisionShape.height)
    s16 unk24;
    s16 flags;                          // 0x26 (CollisionShape.flags)
    s32 unk28;
    s32 contact;                        // 0x2C (CollisionShape.contact)
} RingCollisionShape;

// A ring effect of D_800BAFC0_rings (0x54 bytes).
typedef struct RingEffect {
    s16 x;                              // 0x00 ring centre (Effect_DrawRing_8006FA70's x)
    s16 y;                              // 0x02
    s16 z;                              // 0x04
    s16 unk6;
    s16 r1Z;                            // 0x08 local z of every r1-radius vertex (the r2 vertices get z 0)
    s16 cx;                             // 0x0A
    s16 cy;                             // 0x0C
    u8 n;                               // 0x0E segment count (0x10 from Effect_AllocRing_8006FEDC)
    u8 padF;
    s16 r1;                             // 0x10 radius of the cx/cy-offset vertices
    s16 r2;                             // 0x12 second radius
    s16 angle;                          // 0x14 rotation passed to RotMatrixZ (* 7 / 8 per frame)
    s16 unk16;
    s32 unk18;
    s32 color;                          // 0x1C FT4 colour word (RingShape.color); colorStep is subtracted from it every frame
    u8 pad20[0x40 - 0x20];
    s32 colorStep;                      // 0x40 subtracted from color every frame
    s16 r1ZStep;                        // 0x44 added to r1Z every frame, * 7 / 8 per frame
    s16 r1Step;                         // 0x46 added to r1 every frame, * 15 / 16 per frame
    s16 r2Step;                         // 0x48 added to r2 every frame, * 15 / 16 per frame
    u8 life;                            // 0x4A frames left, 0 = free slot
    u8 addShape;                        // 0x4B nonzero: register a type-0x10 collision shape each frame; set 0 once the shape's contact >> 28 is 6 (attack node type)
    u16 unk4C;
    u8 delay;                           // 0x4E frames before the ring starts (counts down, ring not updated meanwhile)
    u8 unk4F;
    RingCollisionShape *shape;          // 0x50 the type-0x10 collision shape (Collision_AllocShape_80072280)
} RingEffect;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern u8 D_800B1CB0_ringNext;
extern RingEffect D_800BAFC0_rings[16];

extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZ(s32, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern RingCollisionShape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);

// Draws a D_800BAFC0_rings ring: n textured quads between a radius-r1 circle centred on (cx, cy) at local z r1Z and a radius-r2 circle centred on the origin at z 0, rotated by angle about Z and by its matrix, at (x, y, z). Called by Effect_UpdateRings_8006FF48 and SpecterLand_Room53Boss_UpdateShockwave_8013D860 (Specter Land room 53).
void Effect_DrawRing_8006FA70(RingShape *t) {
    RingScratch *scr = (RingScratch *)0x1F800000;
    s16 cx, cy;
    s32 *oz;
    s32 *sxy;
    s32 a;
    s32 r1, r2;
    PolyFT4 *p;
    OtTag *ot;
    u32 u0, u, nu;
    u32 v;
    u16 du;
    u32 col;
    u32 clut;
    u32 v2;

    Matrix_Identity_8004639C(&scr->m);
    RotMatrixZ(t->angle, &scr->m);
    CompMatrix(&t->m, &scr->m, &scr->m);
    scr->m.t[0] = t->x;
    scr->m.t[1] = t->y;
    scr->m.t[2] = t->z;
    CompMatrix(&D_800E7980_viewMatrix, &scr->m, &scr->m);
    SetRotMatrix(&scr->m);
    SetTransMatrix(&scr->m);
    cx = t->cx;
    cy = t->cy;
    r1 = t->r1;
    r2 = t->r2;
    sxy = scr->sxy[0];
    scr->v[1].vz = 0;
    scr->v[0].vz = t->r1Z;
    oz = scr->otz;

    for (a = 0x1000; a >= 0; a -= 0x1000 / t->n) {
        scr->v[1].vx = rcos(a) * r2 / 4096;
        scr->v[1].vy = rsin(a) * r2 / 4096;
        scr->v[0].vx = cx + rcos(a) * r1 / 4096;
        scr->v[0].vy = cy + rsin(a) * r1 / 4096;
        gte_ldv0(&scr->v[0]);
        gte_rtps();
        gte_stsxy(sxy);
        sxy++;
        gte_ldv0(&scr->v[1]);
        gte_rtps();
        gte_stsxy(sxy);
        sxy++;
        gte_stszotz(oz);
        oz++;
    }

    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (OtTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    u0 = t->u0;
    clut = t->clut;
    du = t->du;
    col = t->color;
    v2 = t->dv;
    v = t->v0;
    u = u0;
    {
    s32 (*q)[2] = scr->sxy;
    s32 *pz = scr->otz;
    for (a = 1; a <= t->n; pz++, q++, a++) {
        if ((u32)(*pz - 1) < 0xFFF) {
            nu = u0 + a * du / t->n;
            p->tag.len = 9;
            p->c0 = col | 0x2E000000;
            p->xy0 = q[0][0];
            p->xy1 = q[1][0];
            p->xy2 = q[0][1];
            p->xy3 = q[1][1];
            p->uv0 = (v << 8) | (u & 0xFF) | (clut << 16);
            p->uv1 = (v << 8) | (nu & 0xFF) | 0x3C0000;
            p->uv2 = (u8)u | ((v2 + v) << 8);
            p->uv3 = (u8)nu | ((v2 + v) << 8);
            p->tag.addr = ot[*pz].addr;
            ot[*pz].addr = (u32)p;
            p++;
        }

        u = nu;
    }
    }

    D_800EC410_game.prim = (u8 *)p;
}

// Clears the 16 entries of D_800BAFC0_rings. Called by Effects_ClearPools_8006AA10.
void Effect_ClearRings_8006FEB4(void) {
    s32 i;
    u8 *base;
    RingEffect *p;

    i = 0xF;
    base = (u8 *)&D_800BAFC0_rings;
    p = (RingEffect *)(base + 0x4EC);
    do {
        p->life = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}

// Returns the next D_800BAFC0_rings slot (16-slot ring) after resetting n (0x10), delay, cx, cy and angle. Only caller Effect_SpawnRingsStep_80070190.
RingEffect *Effect_AllocRing_8006FEDC(void) {
    RingEffect *ptr;

    ptr = &D_800BAFC0_rings[D_800B1CB0_ringNext];
    ptr->n = 0x10;
    ptr->delay = 0;
    ptr->cx = 0;
    ptr->cy = 0;
    ptr->angle = 0;
    D_800B1CB0_ringNext = (D_800B1CB0_ringNext + 1) % 16;
    return ptr;
}

// Updates the 16 D_800BAFC0_rings rings (delay, life, radii, colour) and draws them with Effect_DrawRing_8006FA70; a ring can register a type-0x10 collision shape. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdateRings_8006FF48(void) {
    s32 i;
    RingEffect *p;
    RingCollisionShape *o;
    s16 d;
    s16 r;

    i = 15;
    p = D_800BAFC0_rings;
    for (; i >= 0; i--, p++) {
        if (p->life == 0) continue;

        if (p->delay != 0) {
            p->delay--;
            continue;
        }

        p->life--;
        Effect_DrawRing_8006FA70((RingShape *)p);
        p->color -= p->colorStep;
        p->r1Z += p->r1ZStep;
        p->r1 += p->r1Step;
        p->r2 += p->r2Step;
        p->angle = p->angle * 7 / 8;
        p->r1ZStep = p->r1ZStep * 7 / 8;
        p->r1Step = p->r1Step * 15 / 16;
        p->r2Step = p->r2Step * 15 / 16;

        if (p->shape != 0 && ((u32)p->shape->contact >> 28) == 6) {
            p->addShape = 0;
            continue;
        }

        if (p->addShape == 0) continue;
        o = Collision_AllocShape_80072280();
        p->shape = o;

        if (o == 0) continue;
        d = p->r1 - p->r2;
        r = d < 0 ? -d : d;
        if (r > 0x48) r -= 0x40;
        o->x = p->x;
        p->shape->y = p->y;
        p->shape->z = p->z;
        p->shape->radius = (p->r1 + p->r2) / 2;
        p->shape->height = r;
        p->shape->unk24 = p->unk4C | 1;
        p->shape->flags = 0x200;
        Collision_Set_80071EA4(0x10, p->shape, 0);
    }
}

// ---- Spawning rings and chunks -------------------------------------------

// A 3 x s16 vector.
typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

// A 4 x s16 vector.
typedef struct Vec4s16 {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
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
    s8 dx;                              // 0x08 x velocity
    s8 dz;                              // 0x09 z velocity
    s16 vy;                             // 0x0A y velocity
    u16 clut;                           // 0x0C
    u16 tpage;                          // 0x0E
    u8 u;                               // 0x10 u, v, du, dv bytes (Effect_SpawnChunks_80070310 copies them as one word)
    u8 v;                               // 0x11
    u8 du;                              // 0x12
    u8 dv;                              // 0x13
    SVECTOR rot;                        // 0x14
    s16 floorY;                         // 0x1C
    s8 drz;                             // 0x1E rot.vz step
    s8 drx;                             // 0x1F rot.vx/vy step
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
        p = (RingCopy *)Effect_AllocRing_8006FEDC();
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
        p->rot.vx = 0;
        p->rot.vy = 0;
        p->rot.vz = 0;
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
        *(s32 *)&p->u = prm->uv;

        if (--n == 0) break;
    }
}

// ---- Chunk update and zigzag spawn ---------------------------------------

// A POLY_GT3 packet.
typedef struct {
    OtTag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 c1;
    u32 xy1;
    u32 uv1;
    u32 c2;
    u32 xy2;
    u16 uv2;
    u16 pad;
} PolyGT3;

// A face of the chunk model (D_800B2104_chunkFaces): three vertex indices.
typedef struct {
    u8 i0, i1, i2, pad;
} ChunkFace;

// Effect_UpdateChunks_800705C0's scratchpad work area.
typedef struct {
    u8 pad[0x40];
    s32 sxy[8];
    s32 otz;
    s32 opz;
    MATRIX m;
    MATRIX cam;
} ChunkScratch;

// A zigzag template of D_800B2134_zigzagTemplates.
typedef struct {
    u8 texture;                         // 0x00 index into D_800B1C58_stripTextures
    u8 width;                           // 0x01 strip width (Effect_DrawStrip_8006F430's k: k * 164 / otz pixels to each side)
    u16 jitter;                         // 0x02 amplitude of the random offset of the inner points
} ZigzagTemplate;

// A zigzag of D_800BB900_zigzags (0x1C bytes).
typedef struct {
    ZigzagTemplate *tmpl;               // 0x00 entry of D_800B2134_zigzagTemplates
    void *pos;                          // 0x04 pointer to the anchor position (SVECTOR, or VECTOR when posIsVector)
    s16 offX;                           // 0x08 start point offset from pos
    s16 offY;                           // 0x0A
    s16 offZ;                           // 0x0C
    s16 unkE;
    s16 spanX;                          // 0x10 end point = start + span (spawn flag 0x100: span = -offset, so the strip ends at pos)
    s16 spanY;                          // 0x12
    s16 spanZ;                          // 0x14
    s16 unk16;
    s8 life;                            // 0x18 frames left (7 at spawn), 0 = free; points 0..life are built and the strip (life + 1 points) is drawn only on odd values
    u8 posIsVector;                     // 0x19 1 = pos points at an s32 VECTOR, 0 = SVECTOR
    u16 seed;                           // 0x1A random seed for the jitter (rand >> 4 & 0xFF0 at spawn)
} Zigzag;

extern SVECTOR D_800B20A4_chunkVerts[];
extern SVECTOR D_800B20BC_chunkVerts3[]; // = &D_800B20A4_chunkVerts[3]
extern SVECTOR D_800B20D4_chunkVerts6[]; // = &D_800B20A4_chunkVerts[6]
extern u32 D_800B20E4_chunkVertColors[];
extern ChunkFace D_800B2104_chunkFaces[];
extern u8 D_800B213C_zigzagNext;
extern Zigzag D_800BB900_zigzags[8];
extern ZigzagTemplate D_800B2134_zigzagTemplates[];

extern void RotMatrix(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void Effect_Spawn_80069918(s32, void *);

static inline u32 mk(u32 a, u32 b) { return a | b; }

void Effect_UpdateChunks_800705C0(void) {
    ChunkScratch *scr = (ChunkScratch *)0x1F800000;
    VECTOR sc;
    Chunk *e;
    PolyGT3 *p;
    OtTag *ot;
    ChunkFace *f;
    s32 i, j;
    u32 flag;
    u32 tp;
    u32 tpg;
    u32 uu, vv, cl, du, dv;
    u32 uv0, uv1, uv2;

    flag = (D_800EC410_game.room == 0x23) << 25;
    scr->cam = D_800E7980_viewMatrix;

    for (i = 31, e = D_800BB500_chunks; i >= 0; i--, e++) {
        if (e->life == 0) {
            continue;
        }

        e->rot.vx += e->drx;
        e->rot.vy += e->drx;            // vy also steps by drx (the struct has no y rate)
        e->rot.vz += e->drz;
        RotMatrix(&e->rot, &scr->m);
        sc.vx = e->scale << 6;
        sc.vy = e->scale << 6;
        sc.vz = e->scale << 6;
        ScaleMatrix(&scr->m, &sc);
        scr->m.t[0] = e->x;
        scr->m.t[1] = e->y;
        scr->m.t[2] = e->z;
        CompMatrix(&scr->cam, &scr->m, &scr->m);
        SetRotMatrix(&scr->m);
        SetTransMatrix(&scr->m);
        gte_ldv3c(D_800B20A4_chunkVerts);
        gte_rtpt();
        gte_stsxy3c(&scr->sxy[0]);
        gte_stszotz(&scr->otz);

        if ((u32)(scr->otz - 1) >= 0xFFF) {
            continue;
        }

        gte_ldv3c(D_800B20BC_chunkVerts3);
        gte_rtpt();
        gte_stsxy3c(&scr->sxy[3]);
        gte_ldv01c(D_800B20D4_chunkVerts6);
        gte_rtpt();
        gte_stsxy01c(&scr->sxy[6]);
        p = (PolyGT3 *)D_800EC410_game.prim;
        ot = (OtTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        tpg = e->tpage;
        uu = e->u;
        vv = e->v;
        cl = e->clut;
        du = e->du;
        dv = e->dv;

        for (j = 12, f = D_800B2104_chunkFaces; j > 0; j--, f++) {
            uv1 = (vv << 8) | ((u16)uu + du);
            gte_ldsxy3(scr->sxy[f->i0], scr->sxy[f->i1], scr->sxy[f->i2]);
            gte_nclip();
            gte_stopz(&scr->opz);

            if (scr->opz < 0) {
                continue;
            }

            p->tag.len = 9;
            p->c0 = (tpg & 0x9FF) | 0xE1000200;
            p->c0 = mk(flag, D_800B20E4_chunkVertColors[f->i0] | 0x34000000);
            p->xy0 = scr->sxy[f->i0];
            p->uv0 = (vv << 8) | (u16)uu | (cl << 16);
            p->c1 = D_800B20E4_chunkVertColors[f->i1];
            p->xy1 = scr->sxy[f->i1];
            p->uv1 = uv1 | (tpg << 16);
            p->c2 = D_800B20E4_chunkVertColors[f->i2];
            p->xy2 = scr->sxy[f->i2];
            p->uv2 = uu | ((vv + dv) << 8);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
        }

        D_800EC410_game.prim = (u8 *)p;
        e->x += e->dx;
        e->y += e->vy;
        e->z += e->dz;
        e->vy += 6;

        if (e->floorY < e->y) {
            e->y = e->floorY;
            e->dx /= 2;
            e->dz /= 2;
            e->vy = -e->vy / 2;
            if (e->vy < -0x30) {
                e->vy = -0x30;
            }

            if (--e->life != 0) {
                Effect_Spawn_80069918(4, e);
            }
        }
    }
}

void Effect_ClearZigzags_80070BA8(void) {
    Zigzag *p;
    s32 i;

    i = 7;
    p = D_800BB900_zigzags;
    do {
        p->life = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);

    D_800B213C_zigzagNext = 0;
}

void Effect_SpawnZigzag_80070BD0(s32 pos, u8 posIsVector, s32 tmplFlags, s32 scale) {
    Zigzag *p;

    p = &D_800BB900_zigzags[D_800B213C_zigzagNext];
    p->life = 7;
    p->tmpl = &D_800B2134_zigzagTemplates[tmplFlags & 0xFF];
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->seed = (D_800AE9D0_rand1 >> 4) & 0xFF0;
    p->posIsVector = posIsVector;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offX = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offY = (-(D_800AE9D0_rand1 >> 8) * scale) >> 8;
    p->pos = (void *)pos;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offZ = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;

    if (tmplFlags & 0x100) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanX = -p->offX;
        p->offY = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
        p->spanZ = -p->offZ;
        p->spanY = -p->offY;
    } else {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanX = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanY = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanZ = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
    }

    D_800B213C_zigzagNext = (D_800B213C_zigzagNext + 1) % 8;
}

// ---- Zigzag update and debris --------------------------------------------

// A debris piece of D_800BB9E0_debris as Effect_SpawnDebris_80071180 fills it.
typedef struct DebrisInit {
    u8 unk00[0x20];
    Vec4s16 rot;                        // 0x20
    Vec4s16 rotVel;                     // 0x28
    s16 posX;                           // 0x30
    s16 posY;                           // 0x32
    s16 posZ;                           // 0x34
    s16 velX;                           // 0x36
    s16 velY;                           // 0x38
    s16 velZ;                           // 0x3A
    u8 state;                           // 0x3C 3 at spawn, -1 per ground bounce, 0 = free (Debris.state)
    u8 timer;                           // 0x3D
    s16 groundY;                        // 0x3E Ground_GetHeight_80043420 at spawn
    s16 index;                          // 0x40 room model index
    s16 unk42;
} DebrisInit;

// A piece of the debris layout D_800B2140_debrisPieces: offset and scale.
typedef struct DebrisPiece {
    s16 offX;                           // 0x00 offset from the spawn point
    s16 offY;                           // 0x02
    s16 offZ;                           // 0x04
    s16 scaleX;                         // 0x06 Matrix_FromScale_800147F0 scale
    s16 scaleY;                         // 0x08
    s16 scaleZ;                         // 0x0A
} DebrisPiece;

// A debris piece of D_800BB9E0_debris (0x44 bytes).
typedef struct {
    MATRIX mtx;                         // 0x00
    SVECTOR rot;                        // 0x20
    SVECTOR rotVel;                     // 0x28
    Vec3s16 pos;                        // 0x30
    Vec3s16 vel;                        // 0x36
    s8 state;                           // 0x3C
    u8 timer;                           // 0x3D
    s16 groundY;                        // 0x3E
    s16 index;                          // 0x40
} Debris;

// An ordering table's memory, passed to Model_DrawFlags0_80017E7C.
typedef struct { u8 d[0x4078]; } OtBuffer;

extern u8 D_800B1C58_stripTextures[][8];
extern u16 D_800AE9D2_rand2;
extern u8 D_800B213D_debrisNext;
extern DebrisPiece D_800B2140_debrisPieces[];
extern Debris D_800BB9E0_debris[12];
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800E7DC0_projVerts;

extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);
extern void RotMatrixZYX(SVECTOR *rot, MATRIX *m);
extern void MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *out);
extern void RoomModel_Project_8001610C(RoomModel *a, MATRIX *b, MATRIX *c);
extern void Model_DrawFlags0_80017E7C(OtBuffer *a, MATRIX *b, RoomModel *c);

void Effect_UpdateZigzags_80070DF4(void) {
    SVECTOR pts[8];
    SVECTOR base;
    SVECTOR a;
    SVECTOR b;
    Zigzag *p;
    SVECTOR *q;
    s32 i;
    s32 j;
    u16 seed;

    i = 7;
    p = D_800BB900_zigzags;
    for (; i >= 0; i--, p++) {
        if (p->life == 0) continue;
        seed = p->seed;

        if (p->posIsVector == 0) {
            base = *(SVECTOR *)p->pos;
        } else {
            base.vx = ((VECTOR *)p->pos)->vx;
            base.vy = ((VECTOR *)p->pos)->vy;
            base.vz = ((VECTOR *)p->pos)->vz;
        }

        a.vx = base.vx + p->offX;
        a.vy = base.vy + p->offY;
        a.vz = base.vz + p->offZ;
        b.vx = a.vx + p->spanX;
        b.vy = a.vy + p->spanY;
        b.vz = a.vz + p->spanZ;
        q = pts;
        for (j = p->life; j >= 0; q++, j--) {
            q->vx = (a.vx * j + b.vx * (7 - j)) / 7;
            q->vy = (a.vy * j + b.vy * (7 - j)) / 7;
            q->vz = (a.vz * j + b.vz * (7 - j)) / 7;

            if (j > 0 && j < p->life) {
                seed = seed * 5 + 1;
                q->vx += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
                seed = seed * 5 + 1;
                q->vy += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
                seed = seed * 5 + 1;
                q->vz += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
            }
        }

        if (p->life & 1) {
            Effect_DrawStrip_8006F430(pts, p->life + 1, D_800B1C58_stripTextures[p->tmpl->texture], p->tmpl->width);
        }

        p->life--;
    }
}

void Effect_ClearDebris_80071158(void) {
    int i;
    char *p;
    char *base;

    i = 0xB;
    base = (char *)D_800BB9E0_debris;
    p = base + 0x2EC;
    do {
        *(p + 0x3C) = 0;
        i += -1;
        p += -0x44;
    } while (i >= 0);
}

void Effect_SpawnDebris_80071180(Vec3s16 *pos, s32 model) {
    Vec3s16 scale;
    DebrisInit *p;
    s32 groundY;
    s32 i;

    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);
    i = 0;
    p = (DebrisInit *)D_800BB9E0_debris;
    do {
        p->state = 3;
        p->timer = 0;
        p->posX = pos->x + D_800B2140_debrisPieces[i].offX;
        p->posY = pos->y + D_800B2140_debrisPieces[i].offY;
        p->posZ = pos->z + D_800B2140_debrisPieces[i].offZ;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->velX = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->velY = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x5A;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->velZ = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        p->groundY = groundY;
        p->index = model;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->rotVel.x = (D_800AE9D0_rand1 >> 8) - 0x80;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->rotVel.y = (D_800AE9D2_rand2 >> 8) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->rotVel.z = (D_800AE9D0_rand1 >> 8) - 0x80;
        p->rot = p->rotVel;
        scale.x = D_800B2140_debrisPieces[i].scaleX;
        scale.y = D_800B2140_debrisPieces[i].scaleY;
        scale.z = D_800B2140_debrisPieces[i].scaleZ;
        Matrix_FromScale_800147F0(&scale, p);
        // advanced but never used to pick the slot: slots 0-5 are always the ones filled
        D_800B213D_debrisNext = (D_800B213D_debrisNext + 1) % 12;
        i++;
        p++;
    } while (i < 6);
}

void Effect_UpdateDebris_800713D0(void) {
    MATRIX m;
    Debris *d;
    s32 i;
    s16 vy;

    for (i = 11, d = D_800BB9E0_debris; i >= 0; i--, d++) {
        if (d->state == 0) {
            continue;
        }

        d->timer++;
        if (d->state < 2 && (d->timer & 1)) {
            continue;
        }

        RotMatrixZYX(&d->rot, &m);
        m.t[0] = d->pos.x;
        m.t[1] = d->pos.y;
        m.t[2] = d->pos.z;
        MulMatrix0(&m, &d->mtx, &m);
        CompMatrix(&D_800E7980_viewMatrix, &m, &m);
        RoomModel_Project_8001610C(&D_800B4E24_roomModels[d->index], &m, &D_800E7DC0_projVerts);
        Model_DrawFlags0_80017E7C((OtBuffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, &D_800B4E24_roomModels[d->index]);

        d->rot.vx += d->rotVel.vx;
        d->rot.vy += d->rotVel.vy;
        d->rot.vz += d->rotVel.vz;
        d->pos.x += d->vel.x;
        d->pos.y += d->vel.y;
        vy = d->vel.y + 10;
        d->vel.y = vy;
        d->pos.z += d->vel.z;

        if (vy >= 0 && d->pos.y > d->groundY) {
            d->pos.y = d->groundY;
            Effect_Spawn_80069918(5, &d->pos);
            d->state--;
            if (d->state != 0) {
                d->vel.y = -d->vel.y / 3;
            }
        }
    }
}
