#include "ctx.h"

extern void Sound_PlaySE_800878D0(s32 arg0);

void func_800689CC(s32 arg0) {
    s32 sound;

    switch (arg0) {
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