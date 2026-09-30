#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

// // Splash on entering/leaving the swim actions 0xC/0x24: effect 0x100 at the monkey and voice 0x72 (delay 1), the pair Player_SplashIn uses.
void Monkey_Splash_80039268(void) {
    u16 pos[3];

    pos[0] = D_800B4DC8_curMonkey->posX;
    pos[1] = D_800B4DC8_curMonkey->posY;
    pos[2] = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(0x100, pos);
    Monkey_QueueVoice_80033764(0x72, 1);
}
