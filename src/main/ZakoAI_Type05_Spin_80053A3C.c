#include "ctx.h"
#include "zako.h"

// ZakoAI type 0x05: spin-up (arg1!=0, +0x22 to 0x2AA) or spin-down (-0x16 to 0) of turnStep, keeps turnLeft=1
void ZakoAI_Type05_Spin_80053A3C(Zako *arg0, s32 arg1) {
    arg0->turnLeft = 1;
    if (arg1 != 0) {
        if (arg0->turnStep < 0x2AA) {
            arg0->turnStep += 0x22;
        }
    } else {
        arg0->turnStep -= 0x16;
        if (arg0->turnStep < 0) {
            arg0->turnStep = 0;
        }
    }
}
