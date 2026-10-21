#include "ctx.h"
#include "monkey.h"

typedef struct Pair {
    s16 minNode;                        // lower node index of the edge (table sorted by it)
    s16 maxNode;                        // higher node index of the edge
    s32 flags;                          // edge flags (copied to Monkey.edgeFlags; table in docs/monkeys.md)
    s32 param;                          // edge parameter (Monkey_FindEdge out-arg: fly radius, hidden-move length, ...)
} Pair;

extern Monkey *D_800B4DC8_curMonkey;
extern Pair *D_800B4DDC_monkeyEdges;
extern s16 D_800B4DE0_monkeyEdgeCount;

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_HasOpenLink_80038628(s16, s16);

void Monkey_SetEdge_8003B694(s16 from, s16 to) {
    s32 min;
    s32 max;
    s32 i;

    if (Monkey_HasOpenLink_80038628(from, to) == 0) {
        return;
    }

    if (from < to) {
        min = from;
        max = to;
    } else {
        max = from;
        min = to;
    }

    if (D_800B4DC8_curMonkey->edgeA == from && D_800B4DC8_curMonkey->edgeB == to) {
        return;
    }

    D_800B4DC8_curMonkey->edgeFlags = 0;
    D_800B4DC8_curMonkey->edgeA = from;
    D_800B4DC8_curMonkey->edgeB = to;

    for (i = 0; i < D_800B4DE0_monkeyEdgeCount; i++) {
        if (min < D_800B4DDC_monkeyEdges[i].minNode) {
            break;
        }

        if (D_800B4DDC_monkeyEdges[i].minNode == min) {
            if (max < D_800B4DDC_monkeyEdges[i].maxNode) {
                break;
            }

            if (D_800B4DDC_monkeyEdges[i].maxNode == max) {
                D_800B4DC8_curMonkey->edgeFlags = D_800B4DDC_monkeyEdges[i].flags;
                break;
            }
        }
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0 || (D_800B4DC8_curMonkey->edgeFlags & 0x2000000)) {
        D_800B4DC8_curMonkey->collFlags = -0x4000;
    } else {
        D_800B4DC8_curMonkey->collFlags = -0x8000;
    }

    if (D_800B4DC8_curMonkey->edgeFlags & 0x200) {
        D_800B4DC8_curMonkey->avoidNode = from;
    }

    if (D_800B4DC8_curMonkey->edgeFlags & 0x2000) {
        D_800B4DC8_curMonkey->flags.w = D_800B4DC8_curMonkey->flags.w & 0xFF7FFFFF;
    } else {
        D_800B4DC8_curMonkey->flags.w = D_800B4DC8_curMonkey->flags.w | 0x800000;
    }

    if (D_800B4DC8_curMonkey->edgeFlags & 0x4000000) {
        D_800B4DC8_curMonkey->flags.w = D_800B4DC8_curMonkey->flags.w & 0xFFFBFFFF;
    } else {
        D_800B4DC8_curMonkey->flags.w = D_800B4DC8_curMonkey->flags.w | 0x40000;
    }
}
