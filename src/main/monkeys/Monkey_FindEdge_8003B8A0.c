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

s32 Monkey_FindEdge_8003B8A0(s16 from, s16 to, s32 *param) {
    s16 lo;
    s16 hi;
    s32 i;

    lo = from;
    hi = to;
    if (Monkey_HasLink_80038628(from, to) == 0) {
        return 0;
    }
    if (to < from) {
        hi = from;
        lo = to;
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
                *param = D_800B4DDC_monkeyEdges[i].unk8;
                return D_800B4DDC_monkeyEdges[i].unk4;
            }
        }
    }
    return 0;
}
