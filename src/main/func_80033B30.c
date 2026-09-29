#include "ctx.h"

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
} GameState;

extern GameState *D_800B4DC8_curMonkey;

s32 func_80033B30(void) {
    s32 result = 0;
    u8 stage = D_800B4DC8_curMonkey->unk78;

    if (stage == 0x1 || stage == 0xD || stage == 0x10 || stage == 0x13 || stage == 0x3A ||
        stage == 0xE || stage == 0x11 || stage == 0x14 || stage == 0x3B ||
        stage == 0xF || stage == 0x12 || stage == 0x15 || stage == 0x3C) {
        result = 1;
    }
    return result;
}
