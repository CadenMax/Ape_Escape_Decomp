#include "ctx.h"
#include "monkey.h"

typedef struct Struct800B4DB8 {
    char pad0[0x24];
    s16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    char pad26[2];
    s16 posY;                           // 0x28 target posY (low 16 bits of Player/RCCar posY)
    char pad2A[2];
    s16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
} Struct800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 EnemyShot_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, SVECTOR *d);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_ThrowCoconut_8003442C(void) {
    SVECTOR pos;
    SVECTOR dir;

    D_800B4DC8_curMonkey->actionTime = D_800B4DC8_curMonkey->actionTime + 1;
    pos.vx = D_800B4DC8_curMonkey->posX;
    pos.vy = D_800B4DC8_curMonkey->posY + 0xC8;
    pos.vz = D_800B4DC8_curMonkey->posZ;
    // dir.vx is written three times; vy/vz go to EnemyShot_Spawn unset
    dir.vx = D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX;
    dir.vx = D_800B4DB8_monkeyTarget->posY - D_800B4DC8_curMonkey->posY;
    dir.vx = D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ;
    EnemyShot_Spawn_80059324(&pos, D_800B4DC8_curMonkey, 8, &dir);
    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->shotsLeft = D_800B4DC8_curMonkey->shotsLeft - 1;
}
