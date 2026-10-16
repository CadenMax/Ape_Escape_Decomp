#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_SpawnEnemyShot_80033CEC(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_FireMissile_80033E10(void) {
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    m->actionTime = m->actionTime + 1;
    Monkey_SpawnEnemyShot_80033CEC(6);
    Monkey_QueueVoice_80033764(0x4B, 5);
    m = D_800B4DC8_curMonkey;
    m->shotsLeft = m->shotsLeft - 1;
}
