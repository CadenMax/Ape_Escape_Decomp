#include "ctx.h"

typedef struct Unk801396E4 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 tx;                             // MATRIX translation (MATRIX.t[0])
    s32 ty;                             // MATRIX translation (MATRIX.t[1])
    s32 tz;                             // MATRIX translation (MATRIX.t[2])
} Unk801396E4;

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern void func_8002FCE0(s16 *, Unk801396E4 *);
extern void func_80030E80(Unk801396E4 *, Vec3s32 *);

void Cutscene_BuildMatrix_801396E4(Unk801396E4 *mtx, s16 *key, s32 mode) {
    Vec3s32 vec;

    if (mode == 1) {
        func_8002FCE0(&key[6], mtx);
        vec.x = key[0];
        vec.y = key[1];
        vec.z = key[2];
        func_80030E80(mtx, &vec);
        mtx->tx = key[3];
        mtx->ty = key[4];
        mtx->tz = key[5];
        return;
    }
    func_8002FCE0(&key[3], mtx);
    mtx->tx = key[0];
    mtx->ty = key[1];
    mtx->tz = key[2];
}
