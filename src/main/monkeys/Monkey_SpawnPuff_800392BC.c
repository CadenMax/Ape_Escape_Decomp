#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Spawns effect 5 at the monkey; called by Monkey_Hide_80036B44 and func_80036B98 (its counterpart: clears flag 0x40000000, sets 0x10000, collision on).
void Monkey_SpawnPuff_800392BC(void) {
    u16 pos[3];

    pos[0] = D_800B4DC8_curMonkey->posX;
    pos[1] = D_800B4DC8_curMonkey->posY;
    pos[2] = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(5, pos);
}
