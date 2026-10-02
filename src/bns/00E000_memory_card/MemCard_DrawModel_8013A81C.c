#include "ctx.h"
#include "game.h"

typedef struct {
    u8  pad_00[0x3C4];
    s16 clutOffset;                     // scratchpad draw block +0x3C4
    s16 uvOffset;                       // scratchpad draw block +0x3C6
    u8  pad_3C8[0x2C];
    u8  emitFlags;                      // scratchpad draw block +0x3F4
} Scratch;

extern VECTOR D_8013ADF8_modelScale;
extern void func_80030E80(MATRIX *, VECTOR *);
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void func_80030BF0(void *a, MATRIX *m);
extern void func_8002FF70(MATRIX *a, MATRIX *b, MATRIX *c);
extern void RoomModel_Project_8001610C(void *a, MATRIX *m, MATRIX *n);
typedef struct { u8 pad[0xE]; u16 count; } Header;
typedef struct { Header *header; CVECTOR *colors; void *data; } Model;
extern void Model_EmitPrims_800180D8(void *a, void *b, MATRIX *c);

void MemCard_DrawModel_8013A81C(SVECTOR *pos, void *rot, Model *model, s32 light) {
    MATRIX m;
    VECTOR scale;
    Scratch *sp = (Scratch *)0x1F800000;

    void *data = model->data;
    s32 count, i;
    CVECTOR *colors;
    CVECTOR *dst = (CVECTOR *)0x1F800000;

    sp->emitFlags = 0;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    func_80030BF0(rot, &m);
    scale = D_8013ADF8_modelScale;
    func_80030E80(&m, &scale);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
    RoomModel_Project_8001610C(model, &m, &D_800E7DC0_projVerts);
    count = model->header->count;
    colors = model->colors;
    for (i = 0; i < count; i++) {
        gte_ldirv(light, 0, 0);
        gte_ldrgb(&colors[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }
    Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, data, &D_800E7DC0_projVerts);
}
