#include "ctx.h"
#include "monkey.h"

extern MonParams *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

s32 Monkey_AlertVoice_800356E0(void) {
    s32 temp;

    temp = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].variant;
    switch (temp) {
    case 0x40:
    case 0xC0:
        return 0x52;
    // 0x80/0x100/0x180 listed with the default: they move the compare tree's pivot to 0xC0;
    // needed for the byte match
    case 0x80:
    case 0x100:
    case 0x180:
    default:
        return 0x53;
    case 0:
    case 0x140:
        return 0x54;
    }
}
