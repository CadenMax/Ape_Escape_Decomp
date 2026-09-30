#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void func_80036B44(void);
extern void func_800331D0();
extern void func_8003B8A0(s16, s16, s16 *);
extern s32 func_800355FC();

s32 func_80035A10(void) {
    s16 sp10;
    s32 ret;

    if (D_800B4DC8_curMonkey->action != 0x1D) {
        func_80036B44();
    }
    D_800B4DC8_curMonkey->action = 0x1D;
    func_800331D0();
    func_8003B8A0(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0], &sp10);
    ret = func_800355FC();
    D_800B4DC8_curMonkey->moveLen = sp10;
    D_800B4DC8_curMonkey->moveTime = 0;
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->nodeHistory[1];
    if (ret == 0) {
        return 1;
    }
    return 1;
}
