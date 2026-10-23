// effect_ring_part3.c: the third part of effect_ring.c: updating and drawing the chunks, the zigzag pool's
// clear and spawning a zigzag, 0x800705C0-0x80070DF4, Effect_UpdateChunks .. Effect_SpawnZigzag in address
// order. The link layout shows one original file from Effect_DrawRing at 0x8006FA70 to Effect_UpdateDebris
// (0x8006FA70-0x800715F4; nop padding on both sides: 1 word after Effect_DrawStrip, 3 before
// MessageObj_ClearAll at 0x80071600; its data D_800B1C90_rotX90Matrix .. and bss D_800BAFC0_rings .. start
// on 16-byte boundaries; a weak data hint of a second file at Effect_SpawnChunks or Effect_UpdateChunks
// decides nothing); it is split in four only because no single setting of this build reproduces all of it:
// Effect_DrawRing and Effect_UpdateChunks need GNU as with -mhard-float (the loop-invariant hoisting pin),
// Effect_SpawnRingsStep needs MASPSX and Effect_UpdateZigzags MASPSX with -mhard-float. This part builds
// with 2.8.1 -O2 -G0 -mhard-float and GNU as.
#include "ctx.h"
#include "game.h"

// An ordering table entry.
typedef struct {
    u32 addr:24;
    u32 len:8;
} OtTag;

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

// A chunk of D_800BB500_chunks.
typedef struct {
    s16 x, y, z;
    u8 life;
    u8 scale;
    s8 dx;
    s8 dz;
    s16 vy;
    u16 clut;
    u16 tpage;
    u8 u;
    u8 v;
    u8 du;
    u8 dv;
    SVECTOR rot;
    s16 floorY;
    s8 drz;
    s8 drx;
} Chunk;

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

// A zigzag of D_800BB900_zigzags (0x1C bytes).
typedef struct {
    s32 *tmpl;                          // 0x00 entry of D_800B2134_zigzagTemplates
    s32 pos;                            // 0x04 pointer to the anchor position (SVECTOR, or VECTOR when posIsVector)
    s16 offX;                           // 0x08 start point offset from pos
    s16 offY;                           // 0x0A
    s16 offZ;                           // 0x0C
    s16 unkE;
    s16 spanX;                          // 0x10 end point = start + span (spawn flag 0x100: span = -offset, so the strip ends at pos)
    s16 spanY;                          // 0x12
    s16 spanZ;                          // 0x14
    s16 unk16;
    u8 life;                            // 0x18 frames left (7 at spawn), 0 = free; points 0..life are built and the strip (life + 1 points) is drawn only on odd values
    u8 posIsVector;                     // 0x19 1 = pos points at an s32 VECTOR, 0 = SVECTOR
    s16 seed;                           // 0x1A random seed for the jitter (rand >> 4 & 0xFF0 at spawn)
} Zigzag;

extern Game D_800EC410_game;
extern Chunk D_800BB500_chunks[32];
extern MATRIX D_800E7980_viewMatrix;
extern SVECTOR D_800B20A4_chunkVerts[];
extern SVECTOR D_800B20BC_chunkVerts3[]; // = &D_800B20A4_chunkVerts[3]
extern SVECTOR D_800B20D4_chunkVerts6[]; // = &D_800B20A4_chunkVerts[6]
extern u32 D_800B20E4_chunkVertColors[];
extern ChunkFace D_800B2104_chunkFaces[];
extern u8 D_800B213C_zigzagNext;
extern Zigzag D_800BB900_zigzags[];
extern u16 D_800AE9D0_rand1;
extern s32 D_800B2134_zigzagTemplates[];

extern void RotMatrix(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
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
    p->pos = pos;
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
