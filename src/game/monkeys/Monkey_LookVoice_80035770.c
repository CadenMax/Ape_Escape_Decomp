#include "ctx.h"
#include "monkey.h"

extern MonParams *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

// Returns voice 0x55 for MonParams.variant (u16 +0x00) 0x40 or 0xC0, 0x57 for 0 or 0x140, else 0x56; queued when an idle monkey with flags bit19 turns to look toward the target.
s32 Monkey_LookVoice_80035770(void) {
    s32 temp;

    temp = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].variant;
    switch (temp) {
    case 0x40:
    case 0xC0:
        return 0x55;
    // 0x80/0x100/0x180 listed with the default: they move the compare tree's pivot to 0xC0;
    // needed for the byte match
    case 0x80:
    case 0x100:
    case 0x180:
    default:
        return 0x56;
    case 0:
    case 0x140:
        return 0x57;
    }
}
