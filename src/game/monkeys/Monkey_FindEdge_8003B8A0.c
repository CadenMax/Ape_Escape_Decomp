#include "ctx.h"

typedef struct UnkB4DDC {
    s16 minNode;                        // lower node index of the edge (table sorted by it)
    s16 maxNode;                        // higher node index of the edge
    s32 flags;                          // edge flags (copied to Monkey.edgeFlags; table in docs/monkeys.md)
    s32 param;                          // edge parameter (Monkey_FindEdge out-arg: fly radius, hidden-move length, ...)
} UnkB4DDC;

extern UnkB4DDC *D_800B4DDC_monkeyEdges;
extern s16 D_800B4DE0_monkeyEdgeCount;
extern s32 Monkey_HasOpenLink_80038628(s16, s16);

s32 Monkey_FindEdge_8003B8A0(s16 from, s16 to, s32 *param) {
    s16 lo;
    s16 hi;
    s32 i;

    lo = from;
    hi = to;

    if (Monkey_HasOpenLink_80038628(from, to) == 0) {
        return 0;
    }

    if (to < from) {
        hi = from;
        lo = to;
    }

    for (i = 0; i < D_800B4DE0_monkeyEdgeCount; i++) {
        if (lo < D_800B4DDC_monkeyEdges[i].minNode) {
            return 0;
        }

        if (D_800B4DDC_monkeyEdges[i].minNode == lo) {
            if (hi < D_800B4DDC_monkeyEdges[i].maxNode) {
                return 0;
            }

            if (D_800B4DDC_monkeyEdges[i].maxNode == hi) {
                *param = D_800B4DDC_monkeyEdges[i].param;
                return D_800B4DDC_monkeyEdges[i].flags;
            }
        }
    }

    return 0;
}
