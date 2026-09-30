// Monkey_InNodeAnim_80033C00 - verified byte-identical
#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_InNodeAnim_80033C00(void) {
    return (unsigned int)(D_800B4DC8_curMonkey->action - 0x32) < 3;
}
