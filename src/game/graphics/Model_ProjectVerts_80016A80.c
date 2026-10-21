#include "ctx.h"

// gte_ldVXY012 / gte_ldVZ012r (include/gte_extra.h): VXY0-VXY2 written from general registers (with the hazard
// nops between the writes), and VZ0-VZ2 loaded from an SVECTOR[3]


// gte_stsxysz3c (include/gte_extra.h): SXY0/SZ1, SXY1/SZ2, SXY2/SZ3 stored interleaved

typedef struct {
    u8 pad0[0x4];
    u16 count;
} ModelHdr;

typedef struct {
    s32 xy;
    s32 z;
} Vert;

typedef struct {
    u16 count;
    u16 start;
    u8 pad4[8];
} Group;

typedef struct {
    ModelHdr *hdr;
    s32 pad4;
    s32 pad8;
    Group *groups;
    Vert *verts;
    MATRIX *mats;
} Model;

extern Vert D_800E7DC0_projVerts[];

// Projects the model's vertices to the screen with the GTE (RTPT), one bone
// group at a time with that bone's matrix, into D_800E7DC0_projVerts.
void Model_ProjectVerts_80016A80(Model *mdl) {
    s32 i;
    s32 j;
    s32 n;
    s32 end;
    Vert *v;
    MATRIX *mats;
    Group *g;
    Vert *out;
    s32 xy0;
    s32 xy1;
    s32 xy2;

    out = D_800E7DC0_projVerts;
    mats = mdl->mats;
    v = mdl->verts;
    n = mdl->hdr->count;
    g = mdl->groups;

    for (j = 0; j < n; j++) {
        gte_SetRotMatrix(&mats[j + 1]);
        gte_SetTransMatrix(&mats[j + 1]);
        i = g[j].start;
        end = i + g[j].count;
        xy0 = v[i].xy;
        xy1 = v[i + 1].xy;
        xy2 = v[i + 2].xy;

        for (; i < end; i += 3) {
            gte_ldVXY012(xy0, xy1, xy2);
            gte_ldVZ012r(&v[i]);
            gte_rtpt();
            xy0 = v[i + 3].xy;
            xy1 = v[i + 4].xy;
            xy2 = v[i + 5].xy;
            //  three identical arms on ONE line (line notes would stop jump2
            // merging them); they raise the out pointer's alloc priority
            if (xy1 != 0) { gte_stsxysz3c(&out[i]); } else if (xy2 != 0) { gte_stsxysz3c(&out[i]); } else { gte_stsxysz3c(&out[i]); }
        }
    }
}
