#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern u8 D_800A85FC[];

// // 1 when exitReason != 0xB and both room arg0 and room arg1 are in the 0xFF-terminated list D_800A85FC; callers then load the room's alternate file (entry +8 instead of +0).
s32 func_800115F4(s16 arg0, s16 arg1) {
    s32 count;
    s32 i;

    if (D_800EC410.exitReason.b == 0xB) {
        return 0;
    }
    count = 0;
    i = 0;
    while (D_800A85FC[i] != 0xFF) {
        if (D_800A85FC[i] == arg0) {
            count++;
            break;
        }
        i++;
    }
    if (count == 0) {
        return 0;
    }
    i = 0;
    while (D_800A85FC[i] != 0xFF) {
        if (D_800A85FC[i] == arg1) {
            return 1;
        }
        i++;
    }
    return 0;
}
