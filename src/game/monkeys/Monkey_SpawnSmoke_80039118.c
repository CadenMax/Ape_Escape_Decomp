#include "ctx.h"
#include "monkey.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Monkey_Rand_80032E50(void);

// Spawns one smoke puff (effect 7: dark smoke in the running game, in-game tests round 4, S0 flyspark) at a random offset around the monkey; MonkeyAct_Fly while hp < 1000.
void Monkey_SpawnSmoke_80039118(void) {
    Vec3s pos;
    Vec3s at;

    pos.x = D_800B4DC8_curMonkey->posX;
    pos.y = D_800B4DC8_curMonkey->posY;
    pos.z = D_800B4DC8_curMonkey->posZ;
    at.x = pos.x - (((u16)Monkey_Rand_80032E50() % 200) - 100);
    at.y = pos.y - (((u16)Monkey_Rand_80032E50() % 200) - 50);
    at.z = pos.z - (((u16)Monkey_Rand_80032E50() % 200) - 100);
    Effect_Spawn_80069918(7, &at);
}
