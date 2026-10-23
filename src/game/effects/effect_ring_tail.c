// effect_ring_tail.c: the tail of effect_ring.c: updating and drawing the zigzags and the debris pool's
// clear, spawn and update, 0x80070DF4-0x800715F4, Effect_UpdateZigzags .. Effect_UpdateDebris in address
// order. The link layout shows one original file from Effect_DrawRing at 0x8006FA70 to Effect_UpdateDebris
// (0x8006FA70-0x800715F4; nop padding on both sides: 1 word after Effect_DrawStrip, 3 before
// MessageObj_ClearAll at 0x80071600; its data D_800B1C90_rotX90Matrix .. and bss D_800BAFC0_rings .. start
// on 16-byte boundaries; a weak data hint of a second file at Effect_SpawnChunks or Effect_UpdateChunks
// decides nothing); it is split in four only because no single setting of this build reproduces all of it:
// Effect_DrawRing and Effect_UpdateChunks need GNU as with -mhard-float (the loop-invariant hoisting pin),
// Effect_SpawnRingsStep needs MASPSX and Effect_UpdateZigzags MASPSX with -mhard-float. This part builds
// with 2.8.1 -O2 -G0 -mhard-float and MASPSX.
#include "ctx.h"
#include "roommodel.h"
#include "game.h"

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

extern Zigzag D_800BB900_zigzags[8];
extern u8 D_800B1C58_stripTextures[][8];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u8 D_800B213D_debrisNext;
extern DebrisPiece D_800B2140_debrisPieces[];
extern Debris D_800BB9E0_debris[12];
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800E7DC0_projVerts;
extern MATRIX D_800E7980_viewMatrix;
extern Game D_800EC410_game;

extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);
extern void RotMatrixZYX(SVECTOR *rot, MATRIX *m);
extern void MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *out);
extern void CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern void RoomModel_Project_8001610C(RoomModel *a, MATRIX *b, MATRIX *c);
extern void Model_DrawFlags0_80017E7C(OtBuffer *a, MATRIX *b, RoomModel *c);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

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
