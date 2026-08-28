#include "ctx.h"

typedef struct Ent80053AE0 {
    char pad0[0x24];
    s16 unk24;
    char pad26[0x2];
    s16 unk28;
    char pad2A[0x2];
    s16 unk2C;
    char pad2E[0x1A];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C];
    s16 unkA8;
    char padAA[0xA];
    s32 unkB4;
} Ent80053AE0;

extern s32 func_80058240(Ent80053AE0 *, s32, s32, s32, s32, s32, s32);
extern s32 func_8005830C(Ent80053AE0 *, s32);

void func_80053AE0(Ent80053AE0 *arg0) {
    s32 temp;

    if (func_8005830C(arg0, 0) == 6) {
        temp = arg0->unkA8;
        if (temp > 0) {
            arg0->unkA8 = -temp;
        }
        return;
    }
    arg0->unkB4 = func_80058240(arg0, 0xA0, arg0->unk24, (s16)(arg0->unk28 - 0x72), arg0->unk2C, arg0->unk48, arg0->unk4A);
}
