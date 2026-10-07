#include "ctx.h"
#include "monkey.h"

extern MonParams *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

// Returns sound 0x55/0x56/0x57 by the param set's word 0 (0/0x40/0xC0/0x140); queued when an idle monkey with flags bit19 turns to look toward the target.
s32 Monkey_LookVoice_80035770(void) {
    s32 temp;

    temp = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].variant;
    // gotos: a compare tree rooted at 0xC0 with shared return blocks; a switch over the same cases roots
    // the tree at 0x40 instead. Needed for the byte match
    if (temp == 0xC0) {
        goto ret55;
    }
    if (temp <= 0xC0) {
        if (temp == 0x40) {
            goto ret55;
        }
        if (temp > 0x40) {
            goto ret56;
        }
        if (temp == 0) {
            goto ret57;
        }
        goto ret56;
    }
    if (temp == 0x140) {
        goto ret57;
    }
    goto ret56;
ret55:
    return 0x55;
ret56:
    return 0x56;
ret57:
    return 0x57;
}
