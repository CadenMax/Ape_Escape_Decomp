#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern s32 func_80033240(s32 a);
extern s32 func_80033A0C(void);
extern void func_80036BF0(s16);
extern void func_8003B8A0(s16, s16, s16 *);

void func_8003603C(void) {
    s16 sp10;

    D_800B4DC8_curMonkey->unk94 = 0;
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->nodeHistory[1];
    func_8003B8A0(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0], &sp10);
    if ((((D_800B4DC8_curMonkey->action == 0x1A) && (func_80033A0C() == 0)) || (D_800B4DC8_curMonkey->action == 0x35)) && (D_800B4DC8_curMonkey->unk22E == 2)) {
        D_800B4DC8_curMonkey->posY += 0xC8;
    }
    func_80033240(9);
    func_80036BF0(sp10);
}
