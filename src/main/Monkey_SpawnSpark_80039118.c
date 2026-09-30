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

// // Spawns one spark (effect 7) at a random offset around the monkey; MonkeyAct_Fly while unk8E < 1000.
void Monkey_SpawnSpark_80039118(void) {
    Vec3s sp10;
    Vec3s sp18;

    sp10.x = D_800B4DC8_curMonkey->posX;
    sp10.y = D_800B4DC8_curMonkey->posY;
    sp10.z = D_800B4DC8_curMonkey->posZ;
    sp18.x = sp10.x - (((u16)Monkey_Rand_80032E50() % 200) - 100);
    sp18.y = sp10.y - (((u16)Monkey_Rand_80032E50() % 200) - 50);
    sp18.z = sp10.z - (((u16)Monkey_Rand_80032E50() % 200) - 100);
    Effect_Spawn_80069918(7, &sp18);
}
