#include "ctx.h"
#include "roomgrid.h"
#include "game.h"

// H (control reg 26) read into a general register -- local, gte_extra.h style
#define gte_ReadGeomScreen_r( r0 ) __asm__ volatile ( \
        "cfc2   %0, $26"                              \
        : "=r"( r0 ) )

typedef struct {
    u8 pad0[8];
    u16 count;
    u16 padA;
    u32 colors[1];
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    s32 unk4;
    s32 prims;                          // polygon list
} Model;

typedef struct {
    u32 cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    s32 drawMode;                       // Model_DrawScreen mode: 0 model colours, 1 colours / 4, 2 env-mapped
    s8 pad3CC[0x3F4 - 0x3CC];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void Model_ProjectRigid_800161E0(Model *, MATRIX *, void *);
extern void MatrixNormal(MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void Model_EnvMapUVsRigid_80016D80(Model *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, Model *);
extern void Model_EmitPrims_800180D8(void *, s32, void *);

void Model_DrawScreen_800207D4(Model *m, SVECTOR *pos, SVECTOR *rot, VECTOR *scale) {
    MATRIX mt;
    Scratch *s;
    s32 p;
    s32 h;
    s32 i;
    u32 *src;

    p = m->prims;
    Matrix_Identity_8004639C(&mt);
    mt.t[0] = pos->vx - 0xC0;
    mt.t[1] = pos->vy - 0x80;
    mt.t[2] = pos->vz;
    RotMatrixZYX(rot, &mt);
    ScaleMatrix(&mt, scale);
    s = (Scratch *)0x1F800000;
    gte_ReadGeomScreen_r(h);
    gte_SetGeomScreen(0x148);
    Model_ProjectRigid_800161E0(m, &mt, &D_800E7DC0_projVerts);
    gte_SetGeomScreen(h);

    switch (s->drawMode) {
    case 0:
        src = m->hdr->colors;

        for (i = 0; i < m->hdr->count; i++) {
            s->cols[i] = src[i];
        }
        break;
    case 1:
        src = m->hdr->colors;

        for (i = 0; i < m->hdr->count; i++) {
            s->cols[i] = (src[i] & 0xFCFCFC) >> 2;
        }
        break;
    case 2:
        MatrixNormal(&mt, &mt);
        SetRotMatrix(&mt);
        Model_EnvMapUVsRigid_80016D80(m);
        s->emitFlags = 1;
        Model_DrawEnvMap_8001CE74(&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm, &D_800E7DC0_projVerts, m);
        return;
    }

    s->uvOffset = 0;
    s->clutOffset = 0;
    s->emitFlags = 7;
    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm, p, &D_800E7DC0_projVerts);
}
