#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Effect_Explosion_8006B450(s16 a, s16 b, s16 c);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_Explode_80036CA4(void) {
    Effect_Explosion_8006B450(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ);
    Monkey_QueueVoice_80033764(0x79, 0);
    Monkey_QueueVoice_80033764(0x79, 2);
}
