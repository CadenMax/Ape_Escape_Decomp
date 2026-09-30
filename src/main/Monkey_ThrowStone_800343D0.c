#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_SpawnWeapon_80033CEC(s32 a);

void Monkey_ThrowStone_800343D0(void) {
    Monkey *temp_v1;

    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->moveTime = (u16) (temp_v1->moveTime + 1);
    Monkey_SpawnWeapon_80033CEC(7);
    Monkey_QueueVoice_80033764(0x48, 2);
    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->shotsLeft = (u8) (temp_v1->shotsLeft - 1);
}
