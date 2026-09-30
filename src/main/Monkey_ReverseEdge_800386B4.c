#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RefreshNodeDest_800355FC(s32 arg0);

void Monkey_ReverseEdge_800386B4(void) {
    s32 cur;
    s32 prev;

    prev = D_800B4DC8_curMonkey->nodeHistory[1];
    cur = D_800B4DC8_curMonkey->nodeHistory[0];
    D_800B4DC8_curMonkey->nodeHistory[0] = prev;
    D_800B4DC8_curMonkey->nodeHistory[1] = cur;
    Monkey_RefreshNodeDest_800355FC(cur);
}
