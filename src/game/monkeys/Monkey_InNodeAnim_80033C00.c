// True while the current monkey's action is 0x32, 0x33 or 0x34 (the bank-B node animations, Monkey_SetAction).
#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_InNodeAnim_80033C00(void) {
    return (unsigned int)(D_800B4DC8_curMonkey->action - 0x32) < 3;
}
