#include "ctx.h"
#include "zako.h"

typedef struct UnkA {
    s16 x;                              // output point
    s16 y;                              // output point
    s16 z;                              // output point
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkA;

typedef struct Struct800F47F0 {
    s8 pad0[0x14];
    s16 tx;                             // MATRIX.t translation (low half)
    s16 unk16;
    s16 ty;                             // MATRIX.t translation (low half)
    s16 unk1A;
    s16 tz;                             // MATRIX.t translation (low half)
    s16 unk1E;
} Struct800F47F0;

extern Struct800F47F0 D_800F47F0_poseMats[];
extern void ApplyMatrixSV(Struct800F47F0 *, void *, UnkA *);

void Zako_GetBonePoint_80051640(Zako *z, s32 bone, s32 vert, UnkA *out) {
    Struct800F47F0 *mat;

    mat = &D_800F47F0_poseMats[bone];

    if (vert == -1) {
        out->x = mat->tx;
        out->y = mat->ty;
        out->z = mat->tz;
        return;
    }

    ApplyMatrixSV(mat, z->verts + vert * 8, out);
    out->x += mat->tx;
    out->y += mat->ty;
    out->z += mat->tz;
}
