#include "ctx.h"
#include "zako.h"

typedef struct Unk4810 {
    s8 pad0[0x14];
    u16 tx;                             // MATRIX.t translation (low half)
    s8 pad16[2];
    u16 ty;                             // MATRIX.t translation (low half)
    s8 pad1A[2];
    u16 tz;                             // MATRIX.t translation (low half)
    s8 pad1E[2];
} Unk4810;

typedef struct Vec3s {
    u16 x;                              // output vertex position
    u16 y;                              // output vertex position
    u16 z;                              // output vertex position
} Vec3s;

extern Zako D_800E6A20_zako[];
extern Unk4810 D_800F4810_poseMat1[];

extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void ApplyMatrixSV(Unk4810 *, s32, Vec3s *);

s32 Zako_VertexPos_80034D50(s16 slot, u16 mtxIdx, u16 vert, Vec3s *out) {
    Zako *z;
    Unk4810 *mtx;

    z = &D_800E6A20_zako[slot];
    mtx = &D_800F4810_poseMat1[mtxIdx];

    if ((z == 0) || (((u32) z->flags.w >> 4) & 1) == 0) {
        return 0;
    }

    Matrix_FromDirXZ_80014824(&z->dir, z->boneMats);
    Model_PoseBones_800157A0(z, 3);
    ApplyMatrixSV(mtx, (s32) z->verts + (vert << 3), out);
    out->x += mtx->tx;
    out->y += mtx->ty;
    out->z += mtx->tz;
    return 1;
}
