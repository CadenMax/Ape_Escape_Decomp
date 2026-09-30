#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
} D_800EC410_t;

extern Monkey *D_800B4DC8_curMonkey;
extern D_800EC410_t D_800EC410;

s32 func_8003518C(void) {
    s16 x;
    s32 ret;

    if (D_800B4DC8_curMonkey->action == 12 || D_800B4DC8_curMonkey->action == 36) {
        x = D_800B4DC8_curMonkey->unk220 * 2;
    } else if (D_800B4DC8_curMonkey->action == 9) {
        x = D_800B4DC8_curMonkey->unk220 * 15 / 10;
    } else if ((D_800EC410.unk812E == 0x4D && (D_800B4DC8_curMonkey->nodeHistory[0] == 5 || D_800B4DC8_curMonkey->nodeHistory[0] == 6 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x13 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x14 || D_800B4DC8_curMonkey->nodeHistory[0] == 0xB4 || D_800B4DC8_curMonkey->nodeHistory[0] == 0xB5 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9E || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9F || D_800B4DC8_curMonkey->nodeHistory[0] == 0xA4))) {
        x = D_800B4DC8_curMonkey->unk220 / 2;
    } else if (D_800EC410.unk812E == 0x1A && ((D_800B4DC8_curMonkey->nodeHistory[0] == 0x97 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x98 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x99 || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9C || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9D || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9E || D_800B4DC8_curMonkey->nodeHistory[0] == 0x9F || D_800B4DC8_curMonkey->nodeHistory[0] == 0xA0 || D_800B4DC8_curMonkey->nodeHistory[0] == 0xA9 || D_800B4DC8_curMonkey->nodeHistory[0] == 0xAA || D_800B4DC8_curMonkey->nodeHistory[0] == 0xAB || D_800B4DC8_curMonkey->nodeHistory[0] == 0xAD))) {
        x = D_800B4DC8_curMonkey->unk220 / 2;
    } else {
        x = D_800B4DC8_curMonkey->unk220;
    }
    ret = 0;
    if (D_800B4DC8_curMonkey->edgeFlags & 2) {
        if (D_800B4DC8_curMonkey->destDist2 < x) {
            goto one;
        }
    } else if (D_800B4DC8_curMonkey->destDist < x) {
one:
        ret = 1;
    }
    return ret;
}
