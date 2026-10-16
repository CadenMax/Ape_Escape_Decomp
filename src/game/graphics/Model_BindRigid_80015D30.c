#include "ctx.h"

typedef unsigned short u16_;

typedef struct Hdr {
    int unk0;
    u16_ bone;                          // bone the model hangs on
    u16_ vertCount;                     // vertex count
    u16_ colourCount;                   // colour words after the header
    u16_ unkA;
} Hdr;

typedef struct Out {
    Hdr *model;                         // GadgetModel.model
    char *colours;                      // GadgetModel.colours
    char *prims;                        // GadgetModel.prims
    char *verts;                        // GadgetModel.verts
} Out;

void Model_BindRigid_80015D30(Out *out, Hdr *hdr) {
    Hdr *old;

    out->model = hdr;
    out->prims = (char *)hdr + ((hdr->vertCount * 2 + hdr->colourCount) * 4 + 0xC);
    old = hdr;
    hdr = (Hdr *)((char *)hdr + (hdr->colourCount * 4 + 0xC));
    out->colours = (char *)old + 0xC;
    out->verts = (char *)hdr;
}
