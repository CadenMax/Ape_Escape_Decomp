#include "ctx.h"

// // Spawn-entry types that are not placed at room entry and have no bit in the room kill mask: 0x61, 0x63, 0x6D, 0x6E, 0x84 and 0x72-0xB5
s32 Zako_IsNotPlacedType_800505A0(s32 arg0) {
    if (arg0 == 0x61 || arg0 == 0x63 || arg0 == 0x6D || arg0 == 0x6E || arg0 == 0x84 ||
        (u32)(arg0 - 0x72) < 0x44) {
        return 1;
    }
    return 0;
}
