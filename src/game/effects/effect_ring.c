// effect_ring.c: rings, chunks, zigzags and debris, first part: drawing a ring, the ring pool's clear,
// allocation and update, 0x8006FA70-0x80070190, Effect_DrawRing .. Effect_UpdateRings in address order. The
// link layout shows one original file from Effect_DrawRing at 0x8006FA70 to Effect_UpdateDebris
// (0x8006FA70-0x800715F4; nop padding on both sides: 1 word after Effect_DrawStrip, 3 before
// MessageObj_ClearAll at 0x80071600; its data D_800B1C90_rotX90Matrix .. and bss D_800BAFC0_rings .. start
// on 16-byte boundaries; a weak data hint of a second file at Effect_SpawnChunks or Effect_UpdateChunks
// decides nothing); it is split in four only because no single setting of this build reproduces all of it:
// Effect_DrawRing and Effect_UpdateChunks need GNU as with -mhard-float (the loop-invariant hoisting pin),
// Effect_SpawnRingsStep needs MASPSX and Effect_UpdateZigzags MASPSX with -mhard-float. The other parts are
// effect_ring_part2.c, effect_ring_part3.c and effect_ring_tail.c. This part builds with 2.8.1 -O2 -G0
// -mhard-float and GNU as.
#include "ctx.h"
#include "game.h"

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
