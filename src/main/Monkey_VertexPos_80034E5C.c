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

s32 Monkey_VertexPos_80034E5C(u16 arg0, u16 arg1, UnkVec *arg2) {
    UnkF47F0 *temp;

    temp = &D_800F47F0_poseMats[arg0];
    if ((D_800B4DC8_curMonkey == 0) || (D_800B4DC8_curMonkey->state == 0)) {
        return 0;
    }
    func_800300D0(temp, D_800B4DC8_curMonkey->verts + arg1 * 8, arg2);
    arg2->unk0 += temp->unk14;
    arg2->unk2 += temp->unk18;
    arg2->unk4 += temp->unk1C;
    arg2->unk2 += 0xDC;
    return 1;
}
