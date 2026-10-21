#include "ctx.h"
#include "monkey.h"

typedef struct Vec3sL {
    s16 x;
    s16 y;
    s16 z;
} Vec3sL;

extern Monkey *D_800B4DC8_curMonkey;
extern u16 Monkey_Rand_80032E50(void);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Spawns 6 smoke puffs (effect 7: a dense dark cloud in the running game, in-game tests round 4, S0 flysparks) at random offsets around the monkey (x/z -99..+100, y -149..+50); MonkeyAct_Fly while damaged (hp <= 400) and in action 0x20.
void Monkey_SpawnSmokeBurst_80038FF8(void) {
    Vec3sL pos;
    Vec3sL at;
    s32 i;

    pos.x = D_800B4DC8_curMonkey->posX;
    pos.y = D_800B4DC8_curMonkey->posY;
    pos.z = D_800B4DC8_curMonkey->posZ;

    for (i = 0; i < 6; i++) {
        at.x = pos.x - (((u16)Monkey_Rand_80032E50() % 200) - 100);
        at.y = pos.y - (((u16)Monkey_Rand_80032E50() % 200) - 50);
        at.z = pos.z - (((u16)Monkey_Rand_80032E50() % 200) - 100);
        Effect_Spawn_80069918(7, &at);
    }
}
