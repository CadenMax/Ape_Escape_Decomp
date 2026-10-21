#include "ctx.h"

typedef struct {
    u16 unk0;                           // RigidModelHdr.normalOfs (include/gadget.h:105): word offset of the vertCount SVECTORs this function rotates into the UVs
    u16 pad2[2];
    u16 vertCount;                      // vertex count
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
} Model;

typedef struct {
    u8 pad0[6];
    u16 uv;
} UvOut;

extern UvOut D_800EA120_vertWork[];
extern int abs(int);

static inline s32 clamp(s32 t) {
    s32 r;

    if (t >= 0) {
        if (t < 0x40) r = t;
        else r = 0x3F;
    } else {
        r = 0;
    }

    return r;
}

void Model_EnvMapUVsRigid_80016D80(Model *mdl) {
    SVECTOR *v;
    UvOut *out;
    s32 i;
    s32 x, y, z;
    s32 u, w, t;

    i = 0;
    out = D_800EA120_vertWork;
    v = (SVECTOR *)((u32 *)mdl->hdr + mdl->hdr->unk0);

    for (; i < mdl->hdr->vertCount; i++) {
        gte_ldv0(&v[i]);
        gte_rtv0();
        gte_ReadMac3(z);
        gte_ReadMac2(y);
        gte_ReadMac1(x);
        z = abs(z);
        u = ((z * -(y * 40)) >> 24) + 31;
        u = clamp(u);
        t = x * 40;
        t = ((z * t) >> 24) + 31;
        w = clamp(t);
        out[i].uv = (u << 8) | w;
    }
}
