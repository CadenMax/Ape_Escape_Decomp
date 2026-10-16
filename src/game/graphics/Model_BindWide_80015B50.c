#include "ctx.h"

typedef struct Hdr {
    s32 unk0;
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
    u16 vertCount;                      // vertex count (8-byte verts; 16-byte in Model_BindWide / BindAuto with +0xA set)
    u16 colourCount;                    // CVECTOR colour words after the header (+0xC)
    u16 unkA;
    s32 data[1];
} Hdr;

typedef struct Out {
    Hdr *model;                         // model header (bone count at +4)
    void *colours;                      // header + 0xC: CVECTOR colours lit by Model_Draw
    void *prims;                        // polygon list walked by Model_EmitPrims
    void *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    void *verts;                        // vertex array (8 bytes per vertex; 16 for Model_BindWide)
    void *boneMats;                     // MATRIX * per bone (D_800E9D20_boneMats)
} Out;

extern s32 D_800E9D20_boneMats;

void Model_BindWide_80015B50(Out *o, u8 *p) {
    Hdr *h = (Hdr *)p;
    o->model = (Hdr *)p;
    o->bones = p + (h->colourCount * 4 + 0xC);
    p += (o->model->colourCount + o->model->boneCount * 3) * 4 + 0xC;
    o->verts = p;
    o->prims = p + o->model->vertCount * 16;
    o->colours = o->model->data;
    o->boneMats = &D_800E9D20_boneMats;
}
