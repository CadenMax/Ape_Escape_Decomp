#include "ctx.h"

// (new room, old room): 1 for fixed pairs (0x4B, 0x48->0x4C, 4, 3->4, 0x22, 0x21->0x22, 0x20<->0x1E, 8<->6, 9<->0xA). Game_Transition then closes the BGM sequence (Sound_StopAndUnload(3)) and Room_Enter copies the room file's section 0 into D_800EC410_game+0x8238 (the sequence Sound_OpenBGM opens).
s32 Sound_RoomSwapsBGM_80086FD8(s32 newRoom, s32 oldRoom) {
    if (newRoom == 0x4B || (newRoom == 0x48 && oldRoom == 0x4C) ||
        newRoom == 0x4 || (newRoom == 0x3 && oldRoom == 0x4) ||
        newRoom == 0x22 || (newRoom == 0x21 && oldRoom == 0x22) ||
        (newRoom == 0x20 && oldRoom == 0x1E) || (newRoom == 0x1E && oldRoom == 0x20) ||
        (newRoom == 0x8 && oldRoom == 0x6) || (newRoom == 0x6 && oldRoom == 0x8) ||
        (newRoom == 0x9 && oldRoom == 0xA) || (newRoom == 0xA && oldRoom == 0x9)) {
        return 1;
    }
    return 0;
}
