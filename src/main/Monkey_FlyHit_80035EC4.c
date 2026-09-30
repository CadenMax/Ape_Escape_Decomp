#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_SetAction_80033240(s32 a);

void Monkey_FlyHit_80035EC4(void) {
    u16 buf[3];

    buf[0] = D_800B4DC8_curMonkey->posX;
    buf[1] = D_800B4DC8_curMonkey->posY;
    buf[2] = D_800B4DC8_curMonkey->posZ;
    Monkey_SetAction_80033240(0x20);
    Effect_Spawn_80069918(5, buf);
    Effect_Spawn_80069918(5, buf);
    Monkey_QueueVoice_80033764(0x78, 0);
    Monkey_QueueVoice_80033764(0x78, 2);
}
