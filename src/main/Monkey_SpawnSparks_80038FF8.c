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

// // Spawns 6 sparks (effect 7) at random offsets (+-100) around the monkey; MonkeyAct_Fly while damaged (unk8E <= 400) and in action 0x20.
void Monkey_SpawnSparks_80038FF8(void) {
    Vec3sL sp10;
    Vec3sL sp18;
    s32 i;

    sp10.x = D_800B4DC8_curMonkey->posX;
    sp10.y = D_800B4DC8_curMonkey->posY;
    sp10.z = D_800B4DC8_curMonkey->posZ;
    for (i = 0; i < 6; i++) {
        sp18.x = sp10.x - (((u16)Monkey_Rand_80032E50() % 200) - 100);
        sp18.y = sp10.y - (((u16)Monkey_Rand_80032E50() % 200) - 50);
        sp18.z = sp10.z - (((u16)Monkey_Rand_80032E50() % 200) - 100);
        Effect_Spawn_80069918(7, &sp18);
    }
}
