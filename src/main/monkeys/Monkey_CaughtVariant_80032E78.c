#include "ctx.h"
#include "monkey.h"

extern s16 D_800AEC3A_lastCaughtMonkey;
extern MonParams *D_800B4DB0_monParams;

// Param-set word 0 (D_800B4DB0_monParams[id].variant: 0/0x40/0xC0/0x140: CLUT offset, voice set and attached model, include/monkey.h) of the monkey caught last (D_800AEC3A_lastCaughtMonkey, set by Monkey_Think on a net hit).
u16 Monkey_CaughtVariant_80032E78(void) {
    return D_800B4DB0_monParams[D_800AEC3A_lastCaughtMonkey].variant;
}
