#include "ctx.h"

// (new room, old room): 1 for fixed pairs (0x4B, 0x48->0x4C, 4, 3->4, 0x22, 0x21->0x22, 0x20<->0x1E, 8<->6, 9<->0xA). Game_Transition then closes the BGM sequence (Sound_StopAndUnload(3)) and Room_Enter copies the room file's section 0 into D_800EC410_game+0x8238 (the sequence Sound_OpenBGM opens).
s32 Sound_RoomSwapsBGM_80086FD8(s32 arg0, s32 arg1) {
    if (arg0 == 0x4B || (arg0 == 0x48 && arg1 == 0x4C) ||
        arg0 == 0x4 || (arg0 == 0x3 && arg1 == 0x4) ||
        arg0 == 0x22 || (arg0 == 0x21 && arg1 == 0x22) ||
        (arg0 == 0x20 && arg1 == 0x1E) || (arg0 == 0x1E && arg1 == 0x20) ||
        (arg0 == 0x8 && arg1 == 0x6) || (arg0 == 0x6 && arg1 == 0x8) ||
        (arg0 == 0x9 && arg1 == 0xA) || (arg0 == 0xA && arg1 == 0x9)) {
        return 1;
    }
    return 0;
}
