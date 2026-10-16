#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Spawns small bubbles (effect 0x14, seen rising from the underwater monkey in the running game, in-game tests round 4, S0 wake) at the monkey; Monkey_Think in swim actions 0xC/0x24 for 10 of every 50 frames.
void Monkey_SpawnSwimBubbles_80039220(void) {
    u16 pos[3];

    pos[0] = D_800B4DC8_curMonkey->posX;
    pos[1] = D_800B4DC8_curMonkey->posY;
    pos[2] = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(0x14, pos);
}
