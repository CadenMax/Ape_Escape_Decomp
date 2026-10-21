#include "ctx.h"

extern void Sound_PlaySE_800878D0(s32 arg0);

// Plays SE 0x84-0x8B by a small id (0/4 -> 0x86, 2/5 -> 0x84, 3 -> 0x85, 7-11 -> 0x87-0x8B, 6 silent). Used by the state script (op 8), PlayerAct_Land (9), Player_HandleContact (8, 9, 0xB), Player_Update (10), Capture_Update (5, 6) and action 18 (2).
void Player_PlaySE_800689CC(s32 id) {
    s32 sound;

    switch (id) {
    case 0:
    case 4:
        sound = 0x86;
        break;
    case 3:
        sound = 0x85;
        break;
    case 2:
    case 5:
        sound = 0x84;
        break;
    case 7:
        sound = 0x87;
        break;
    case 8:
        sound = 0x88;
        break;
    case 9:
        sound = 0x89;
        break;
    case 10:
        sound = 0x8A;
        break;
    case 11:
        sound = 0x8B;
        break;
    case 6:
        return;
    }

    Sound_PlaySE_800878D0(sound);
}