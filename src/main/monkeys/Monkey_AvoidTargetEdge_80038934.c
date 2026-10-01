#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_HasLink_80038628(s16, s16);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_TargetEdgeDots_8003B554(s16 *, s16 *);
extern s32 func_8002FC40(s32);
extern void Monkey_ReverseEdge_800386B4(void);

void Monkey_AvoidTargetEdge_80038934(void) {
    s16 dot0;
    s16 dot1;
    s32 cur;
    s32 next;
    s32 tgt;
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    cur = m->nodeHistory[0];
    tgt = m->avoidNode;
    if (cur == tgt) {
        Monkey_ReverseEdge_800386B4();
        return;
    }
    next = m->nodeHistory[1];
    if (next == tgt) {
        return;
    }
    if (Monkey_HasLink_80038628((s16) cur, (s16) next) == 0) {
        return;
    }
    if (Monkey_HasLink_80038628(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]) == 0) {
        Monkey_ReverseEdge_800386B4();
        return;
    }
    if ((u16) (Monkey_Rand_80032E50() % 10) < 7) {
        return;
    }
    if (Monkey_TargetEdgeDots_8003B554(&dot0, &dot1) == 0) {
        return;
    }
    if (dot0 > func_8002FC40(0x2AA)) {
        if (dot0 > dot1) {
            Monkey_ReverseEdge_800386B4();
        }
    }
}
