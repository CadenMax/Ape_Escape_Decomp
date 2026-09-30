#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RefreshNodeDest_800355FC(s32 arg0);

void Monkey_ReverseEdge_800386B4(void) {
    s32 temp1;
    s32 temp2;

    temp2 = D_800B4DC8_curMonkey->nodeHistory[1];
    temp1 = D_800B4DC8_curMonkey->nodeHistory[0];
    D_800B4DC8_curMonkey->nodeHistory[0] = temp2;
    D_800B4DC8_curMonkey->nodeHistory[1] = temp1;
    Monkey_RefreshNodeDest_800355FC(temp1);
}
