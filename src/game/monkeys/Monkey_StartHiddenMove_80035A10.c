#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_Hide_80036B44(void);
extern void Monkey_RestartAnim_800331D0();
extern void Monkey_FindEdge_8003B8A0(s16, s16, s16 *);
extern s32 Monkey_RefreshNodeDest_800355FC();

s32 Monkey_StartHiddenMove_80035A10(void) {
    s16 len;
    s32 ret;

    if (D_800B4DC8_curMonkey->action != 0x1D) {
        Monkey_Hide_80036B44();
    }

    D_800B4DC8_curMonkey->action = 0x1D;
    Monkey_RestartAnim_800331D0();
    Monkey_FindEdge_8003B8A0(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0], &len);
    ret = Monkey_RefreshNodeDest_800355FC();
    D_800B4DC8_curMonkey->actionLen = len;
    D_800B4DC8_curMonkey->actionTime = 0;
    D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[1];

    if (ret == 0) {
        return 1;
    }

    return 1;
}
