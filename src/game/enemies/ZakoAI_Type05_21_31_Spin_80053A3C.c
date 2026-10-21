#include "ctx.h"
#include "zako.h"

// ZakoAI types 0x05/0x21/0x31: spin-up (spinUp!=0, +0x22 to 0x2AA) or spin-down (-0x16 to 0) of turnStep, keeps turnLeft=1
void ZakoAI_Type05_21_31_Spin_80053A3C(Zako *z, s32 spinUp) {
    z->turnLeft = 1;

    if (spinUp != 0) {
        if (z->turnStep < 0x2AA) {
            z->turnStep += 0x22;
        }
    } else {
        z->turnStep -= 0x16;
        if (z->turnStep < 0) {
            z->turnStep = 0;
        }
    }
}
