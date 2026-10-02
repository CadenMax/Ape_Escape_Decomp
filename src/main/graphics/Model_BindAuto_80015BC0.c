#include "ctx.h"

typedef struct Hdr {
    s32 unk0;
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
    u16 vertCount;                      // vertex count (8-byte verts; 16-byte in Model_BindWide / BindAuto with +0xA set)
    u16 colourCount;                    // CVECTOR colour words after the header (+0xC)
    u16 unkA;                           // probably the env-map flag: nonzero selects 16-byte verts (Model_BindAuto) and the env-map path (Model_DrawEnvOrLit)
    s32 data[1];
} Hdr;

typedef struct Out {
    Hdr *model;                         // model header (bone count at +4)
    void *colours;                      // header + 0xC: CVECTOR colours lit by Model_Draw
    void *prims;                        // polygon list walked by Model_EmitPrims
    void *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    u8 *verts;                          // vertex array (8 bytes per vertex; 16 for Model_BindWide)
    void *boneMats;                     // MATRIX * per bone (D_800E9D20_boneMats)
} Out;

extern s32 D_800E9D20_boneMats;

void Model_BindAuto_80015BC0(Out *o, u8 *p) {
    Hdr *h = (Hdr *)p;
    o->model = (Hdr *)p;
    o->bones = p + (h->colourCount * 4 + 0xC);
    p += (o->model->colourCount + o->model->boneCount * 3) * 4 + 0xC;
    o->verts = p;
    o->colours = o->model->data;
    {
        u8 *b;
        s32 s;
        if (o->model->unkA != 0) {
            b = o->verts;
            s = o->model->vertCount * 16;
        } else {
            b = o->verts;
            s = o->model->vertCount * 8;
        }
        b += s;
        do {
            o->prims = b;
        } while (0);
    }
    o->boneMats = &D_800E9D20_boneMats;
}
