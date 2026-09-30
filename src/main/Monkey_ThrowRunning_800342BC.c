#include "ctx.h"
#include "monkey.h"

typedef struct Struct800B4DB8 {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    s16 unk28;
    char pad2A[2];
    s16 unk2C;
} Struct800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Weapon_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, s32 d);
extern u16 Monkey_Rand_80032E50(void);

void Monkey_ThrowRunning_800342BC(s16 arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    p->moveTime++;
    sp10.vx = p->posX;
    sp10.vy = p->posY - 200;
    sp10.vz = p->posZ;
    if (arg0 == 6) {
        Weapon_Spawn_80059324(&sp10, D_800B4DC8_curMonkey, 10, Monkey_Rand_80032E50() % 3);
    } else {
        sp18.vx = D_800B4DB8_monkeyTarget->unk24 - p->posX;
        sp18.vx = D_800B4DB8_monkeyTarget->unk28 - p->posY;
        sp18.vx = D_800B4DB8_monkeyTarget->unk2C - p->posZ;
        Weapon_Spawn_80059324(&sp10, p, 5, (s32)&sp18);
    }
    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->lampFlash = 10;
    D_800B4DC8_curMonkey->shotsLeft--;
}
