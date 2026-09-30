#include "ctx.h"
#include "zako.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkA;

typedef struct Struct800F47F0 {
    s8 pad0[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Struct800F47F0;

extern Struct800F47F0 D_800F47F0_poseMats[];
extern void func_800300D0(Struct800F47F0 *, void *, UnkA *);

void Zako_GetBonePoint_80051640(Zako *z, s32 bone, s32 vert, UnkA *out) {
    Struct800F47F0 *mat;

    mat = &D_800F47F0_poseMats[bone];
    if (vert == -1) {
        out->unk0 = mat->unk14;
        out->unk2 = mat->unk18;
        out->unk4 = mat->unk1C;
        return;
    }
    func_800300D0(mat, z->verts + vert * 8, out);
    out->unk0 += mat->unk14;
    out->unk2 += mat->unk18;
    out->unk4 += mat->unk1C;
}
