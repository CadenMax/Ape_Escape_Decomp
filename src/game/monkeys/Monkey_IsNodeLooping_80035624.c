#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

s32 Monkey_IsNodeLooping_80035624(void) {
    if (D_800B4DC8_curMonkey->nodeHistory[0] == D_800B4DC8_curMonkey->nodeHistory[1]) {
        if (D_800B4DC8_curMonkey->nodeHistory[0] == D_800B4DC8_curMonkey->nodeHistory[2]) {
            return 1;
        }
    } else if ((D_800B4DC8_curMonkey->nodeHistory[0] == D_800B4DC8_curMonkey->nodeHistory[2]) &&
               (*(s32 *)&D_800B4DC8_curMonkey->nodeHistory[1] == *(s32 *)&D_800B4DC8_curMonkey->nodeHistory[3]) &&
               (D_800B4DC8_curMonkey->nodeHistory[3] == D_800B4DC8_curMonkey->nodeHistory[5])) {
        return 1;
    }

    if (D_800B4DC8_curMonkey->nodeHistory[0] == D_800B4DC8_curMonkey->nodeHistory[3]) {
        if (D_800B4DC8_curMonkey->nodeHistory[1] == D_800B4DC8_curMonkey->nodeHistory[4]) {
            if (D_800B4DC8_curMonkey->nodeHistory[2] == D_800B4DC8_curMonkey->nodeHistory[5]) {
                return 1;
            }
        }
    }

    return 0;
}
