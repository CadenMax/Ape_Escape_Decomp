#include "ctx.h"
#include "monkey.h"

typedef struct UnkF47F0 {
    u8 unk00[0x14];
    s16 tx;                             // MATRIX t[0] (low 16 bits): bone translation
    s16 unk16;
    s16 ty;                             // MATRIX t[1] (low 16 bits): bone translation
    s16 unk1A;
    s16 tz;                             // MATRIX t[2] (low 16 bits): bone translation
    s16 unk1E;
} UnkF47F0;

typedef struct UnkVec {
    s16 x;                              // output position x
    s16 y;                              // output position y
    s16 z;                              // output position z
} UnkVec;

extern UnkF47F0 D_800F47F0_poseMats[];
extern Monkey *D_800B4DC8_curMonkey;
extern void ApplyMatrixSV(UnkF47F0 *, void *, UnkVec *);

s32 Monkey_VertexPos_80034E5C(u16 bone, u16 vert, UnkVec *out) {
    UnkF47F0 *mat;

    mat = &D_800F47F0_poseMats[bone];

    if ((D_800B4DC8_curMonkey == 0) || (D_800B4DC8_curMonkey->state == 0)) {
        return 0;
    }

    ApplyMatrixSV(mat, D_800B4DC8_curMonkey->verts + vert * 8, out);
    out->x += mat->tx;
    out->y += mat->ty;
    out->z += mat->tz;
    out->y += 0xDC;
    return 1;
}
