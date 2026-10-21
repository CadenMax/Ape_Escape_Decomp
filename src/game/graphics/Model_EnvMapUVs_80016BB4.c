#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 ngroups;
    u16 vofs;
} ModelHdr;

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
    SVECTOR *verts;
    MATRIX *mats;
} Model;

typedef struct {
    u8 pad0[6];
    u16 uv;
} UvOut;

extern UvOut D_800EA120_vertWork[];
extern int abs(int);

static inline s32 clamp(s32 t) {
    s32 r;
    s32 c;
    if (t >= 0) { c = t; } else { c = t; }
    if (c >= 0) {
        r = t;
        if (c >= 0x40) r = 0x3F;
    } else {
        r = 0;
    }

    return r;
}

void Model_EnvMapUVs_80016BB4(Model *mdl) {
    UvOut *out;
    SVECTOR *v;
    MATRIX *mats;
    s32 i, j, k, end;
    s32 x, y, z;
    s32 u, w, t;
    s32 q;

    out = D_800EA120_vertWork;
    v = &mdl->verts[mdl->hdr->vofs];
    mats = mdl->mats;

    for (j = 0; j < mdl->hdr->ngroups; j++) {
        gte_SetRotMatrix(&mats[j + 1]);
        gte_SetTransMatrix(&mats[j + 1]);
        k = mdl->groups[j].start;
        end = k + mdl->groups[j].count;
        for (i = k; i < end; i++) {
            gte_ldv0(&v[i]);
            gte_rtv0();
            gte_ReadMac3(z);
            gte_ReadMac2(y);
            gte_ReadMac1(x);
            z = abs(z);
            t = ((z * -(y * 40)) >> 24) + 31;
            q = clamp(t);
            t = x * 40;
            w = ((z * t) >> 24) + 31;
            { s32 r, c;

            if (w >= 0) { c = w; } else { c = w; }
            u = q;

            if (c >= 0) { r = w; if (c >= 0x40) r = 0x3F; } else { r = 0; }
            w = r; }
            out[i].uv = w | (u << 8);
        }
    }
}
