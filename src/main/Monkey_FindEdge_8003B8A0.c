#include "ctx.h"

typedef struct UnkB4DDC {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} UnkB4DDC;

extern UnkB4DDC *D_800B4DDC_monkeyEdges;
extern s16 D_800B4DE0_monkeyEdgeCount;
extern s32 Monkey_HasLink_80038628(s16, s16);

s32 Monkey_FindEdge_8003B8A0(s16 arg0, s16 arg1, s32 *arg2) {
    s16 lo;
    s16 hi;
    s32 i;

    lo = arg0;
    hi = arg1;
    if (Monkey_HasLink_80038628(arg0, arg1) == 0) {
        return 0;
    }
    if (arg1 < arg0) {
        hi = arg0;
        lo = arg1;
    }
    for (i = 0; i < D_800B4DE0_monkeyEdgeCount; i++) {
        if (lo < D_800B4DDC_monkeyEdges[i].unk0) {
            return 0;
        }
        if (D_800B4DDC_monkeyEdges[i].unk0 == lo) {
            if (hi < D_800B4DDC_monkeyEdges[i].unk2) {
                return 0;
            }
            if (D_800B4DDC_monkeyEdges[i].unk2 == hi) {
                *arg2 = D_800B4DDC_monkeyEdges[i].unk8;
                return D_800B4DDC_monkeyEdges[i].unk4;
            }
        }
    }
    return 0;
}
