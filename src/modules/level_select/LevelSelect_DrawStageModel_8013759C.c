#include "ctx.h"
#include "game.h"

typedef struct {
    u8  pad_00[0x3C4];
    s16 clutOffset;                     // scratchpad draw block 0x1F8003C4
    s16 uvOffset;                       // scratchpad draw block 0x1F8003C6
    u8  pad_3C8[0x2C];
    u8  emitFlags;                      // scratchpad draw block 0x1F8003F4
} Scratch;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void RotMatrix(void *a, MATRIX *m);
extern void CompMatrix(MATRIX *a, MATRIX *b, MATRIX *c);
extern void RoomModel_Project_8001610C(void *a, MATRIX *m, MATRIX *n);
typedef struct { u8 pad[0xE]; u16 count; } Header;
typedef struct { Header *header; CVECTOR *colors; void *data; } Model;
extern void Model_EmitPrims_800180D8(void *a, void *b, MATRIX *c);

// Draws a lit model at `pos` with rotation `rot`; shade scales its vertex
// colours through the GTE (0x1000 = full; LevelSelect_Main passes 0x200 to DrawStageModel
// to dim locked levels, 0x1000 everywhere else). LevelSelect_DrawStageModel_8013759C and
// LevelSelect_DrawModel_801376F0 differ only in the byte written to scratchpad 0x1F8003F4
// (0 vs 1), the model emitters' flags byte (bit 1 is tested by every Model_Emit*).
void LevelSelect_DrawStageModel_8013759C(SVECTOR *pos, void *rot, Model *model, s32 shade) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    void *data = model->data;
    s32 count, i;
    CVECTOR *colors;
    CVECTOR *dst = (CVECTOR *)0x1F800000;

    sp->emitFlags = 0;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    RotMatrix(rot, &m);
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    RoomModel_Project_8001610C(model, &m, &D_800E7DC0_projVerts);
    count = model->header->count;
    colors = model->colors;

    for (i = 0; i < count; i++) {
        gte_ldirv(shade, 0, 0);
        gte_ldrgb(&colors[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }

    Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, data, &D_800E7DC0_projVerts);
}
