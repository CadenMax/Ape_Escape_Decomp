#include "ctx.h"
#include "monkey.h"

typedef struct Unk800B4DB0 {
    s8 unk0[4];
    s16 unk4;
    s8 unk6[0x82];
} Unk800B4DB0;

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern u32 D_800AEC40_monkeyClock;
extern Unk800B4DB0 *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_IsSwimming_80033C20(void);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Every 3rd frame spawns effect 9 at the feet (pos, y-0x20) while the param set's Speed2 is non-zero, except in actions 0x1A/0x35/0xC/0x24; called on jump/run starts and in running actions 3/8.
void Monkey_SpawnFootEffect_80038F20(void) {
    Vec3s16 sp10;
    Monkey *p;
    u8 state;

    if (D_800AEC40_monkeyClock % 3 != 0) {
        return;
    }
    p = D_800B4DC8_curMonkey;
    if (D_800B4DB0_monParams[p->id].unk4 == 0) {
        return;
    }
    state = p->action;
    if (state == 0x1A) {
        return;
    }
    if (state == 0x35) {
        return;
    }
    if (Monkey_IsSwimming_80033C20() != 0) {
        return;
    }
    sp10.x = D_800B4DC8_curMonkey->posX;
    sp10.y = D_800B4DC8_curMonkey->posY - 0x20;
    sp10.z = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(9, &sp10);
}
