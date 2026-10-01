#include "ctx.h"
#include "monkey.h"

typedef struct Pair {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Pair;

extern Monkey *D_800B4DC8_curMonkey;
extern Pair *D_800B4DDC_monkeyEdges;
extern s16 D_800B4DE0_monkeyEdgeCount;

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_HasLink_80038628(s16, s16);

void Monkey_SetEdge_8003B694(s16 from, s16 to) {
    s32 min;
    s32 max;
    s32 i;

    if (Monkey_HasLink_80038628(from, to) == 0) {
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
        if (min < D_800B4DDC_monkeyEdges[i].unk0) {
            break;
        }
        if (D_800B4DDC_monkeyEdges[i].unk0 == min) {
            if (max < D_800B4DDC_monkeyEdges[i].unk2) {
                break;
            }
            if (D_800B4DDC_monkeyEdges[i].unk2 == max) {
                D_800B4DC8_curMonkey->edgeFlags = D_800B4DDC_monkeyEdges[i].unk4;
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
