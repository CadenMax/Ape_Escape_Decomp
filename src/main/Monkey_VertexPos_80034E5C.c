#include "ctx.h"
#include "monkey.h"

typedef struct UnkF47F0 {
    u8 unk00[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} UnkF47F0;

typedef struct UnkVec {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} UnkVec;

extern UnkF47F0 D_800F47F0_poseMats[];
extern Monkey *D_800B4DC8_curMonkey;
extern void func_800300D0(UnkF47F0 *, void *, UnkVec *);

s32 Monkey_VertexPos_80034E5C(u16 bone, u16 vert, UnkVec *out) {
    UnkF47F0 *mat;

    mat = &D_800F47F0_poseMats[bone];
    if ((D_800B4DC8_curMonkey == 0) || (D_800B4DC8_curMonkey->state == 0)) {
        return 0;
    }
    func_800300D0(mat, D_800B4DC8_curMonkey->verts + vert * 8, out);
    out->unk0 += mat->unk14;
    out->unk2 += mat->unk18;
    out->unk4 += mat->unk1C;
    out->unk2 += 0xDC;
    return 1;
}
