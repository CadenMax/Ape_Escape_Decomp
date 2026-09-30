#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_SpawnWeapon_80033CEC(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_FireMissile_80033E10(void) {
    Monkey *temp_v1;

    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->moveTime = temp_v1->moveTime + 1;
    Monkey_SpawnWeapon_80033CEC(6);
    Monkey_QueueVoice_80033764(0x4B, 5);
    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->shotsLeft = temp_v1->shotsLeft - 1;
}
