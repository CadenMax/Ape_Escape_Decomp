#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// // Spawns effect 0x14 at the monkey; Monkey_Think in actions 0xC/0x24 for 10 of every 50 frames.
void func_80039220(void) {
    u16 buf[3];

    buf[0] = D_800B4DC8_curMonkey->posX;
    buf[1] = D_800B4DC8_curMonkey->posY;
    buf[2] = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(0x14, buf);
}
