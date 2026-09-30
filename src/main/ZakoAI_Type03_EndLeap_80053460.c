#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type03_EnterGoHome_80052EF4(Zako *arg0);
extern void Zako_SetVelY_8005327C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);

// ZakoAI type 0x03: after a leap lands (flags bit 20) restore hit size; type 0x49 re-leaps if it sees the player, else return home
void ZakoAI_Type03_EndLeap_80053460(Zako *arg0) {
    u32 temp_v1;

    temp_v1 = arg0->flags.w;
    if ((temp_v1 >> 0x14) & 1) {
        arg0->flags.w = temp_v1 & 0xFFEFFFFF;
        arg0->radius = 0x5A;
        arg0->viewRadius = 0xE4;
        if ((Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x600) != 0) && (arg0->type == 0x49)) {
            arg0->state = 0xA;
            arg0->unk8F = 0;
            Zako_SetVelY_8005327C(arg0, -0x2A);
            return;
        }
        ZakoAI_Type03_EnterGoHome_80052EF4(arg0);
        arg0->turnSpeed = 0x5B;
    }
}
