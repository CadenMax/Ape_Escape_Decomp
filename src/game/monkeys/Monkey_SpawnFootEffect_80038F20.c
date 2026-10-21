#include "ctx.h"
#include "monkey.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern u32 D_800AEC40_monkeyClock;
extern MonParams *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_IsSwimming_80033C20(void);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Every 3rd frame spawns effect 9 at the monkey's position with y - 0x20 while the param set's Speed2 is non-zero, except in actions 0x1A/0x35/0xC/0x24;
// called by Monkey_StartJump, Monkey_StartJumpPhased, Monkey_StartJumpUp, Monkey_SolveJump, Monkey_StartNotice and MonkeyAct_MoveAlert (actions 3/8).
void Monkey_SpawnFootEffect_80038F20(void) {
    Vec3s16 pos;
    Monkey *m;
    u8 act;

    if (D_800AEC40_monkeyClock % 3 != 0) {
        return;
    }

    m = D_800B4DC8_curMonkey;
    if (D_800B4DB0_monParams[m->id].speed2 == 0) {
        return;
    }

    act = m->action;
    if (act == 0x1A) {
        return;
    }

    if (act == 0x35) {
        return;
    }

    if (Monkey_IsSwimming_80033C20() != 0) {
        return;
    }

    pos.x = D_800B4DC8_curMonkey->posX;
    pos.y = D_800B4DC8_curMonkey->posY - 0x20;
    pos.z = D_800B4DC8_curMonkey->posZ;
    Effect_Spawn_80069918(9, &pos);
}
