#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_SpawnEnemyShot_80033CEC(s32 a);

void Monkey_ThrowStone_800343D0(void) {
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    m->actionTime = (u16) (m->actionTime + 1);
    Monkey_SpawnEnemyShot_80033CEC(7);
    Monkey_QueueVoice_80033764(0x48, 2);
    m = D_800B4DC8_curMonkey;
    m->shotsLeft = (u8) (m->shotsLeft - 1);
}
