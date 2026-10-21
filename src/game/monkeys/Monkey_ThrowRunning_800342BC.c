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

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 EnemyShot_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, s32 d);
extern u16 Monkey_Rand_80032E50(void);

// slot is the attack slot from Monkey_PickRunAttack (MonkeyAct_MoveAlert): slot 6 spawns enemy shot kind 10, any other kind 5.
void Monkey_ThrowRunning_800342BC(s16 slot) {
    SVECTOR pos;
    SVECTOR dir;
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    m->actionTime++;
    pos.vx = m->posX;
    pos.vy = m->posY - 200;
    pos.vz = m->posZ;

    if (slot == 6) {
        EnemyShot_Spawn_80059324(&pos, D_800B4DC8_curMonkey, 10, Monkey_Rand_80032E50() % 3);
    } else {
        // dir.vx is written three times; vy/vz go to EnemyShot_Spawn unset
        dir.vx = D_800B4DB8_monkeyTarget->posX - m->posX;
        dir.vx = D_800B4DB8_monkeyTarget->posY - m->posY;
        dir.vx = D_800B4DB8_monkeyTarget->posZ - m->posZ;
        EnemyShot_Spawn_80059324(&pos, m, 5, (s32)&dir);
    }

    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->lampFlash = 10;
    D_800B4DC8_curMonkey->shotsLeft--;
}
