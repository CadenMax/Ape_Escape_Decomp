#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Spawns effect 5 at the monkey (the puff of Monkey_Hide / Monkey_Show).
void Monkey_SpawnPuff_800392BC(void) {
    u16 pos[3];

    pos[0] = D_800B4DC8_curMonkey->posX;
    pos[1] = D_800B4DC8_curMonkey->posY;
    pos[2] = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(5, pos);
}
