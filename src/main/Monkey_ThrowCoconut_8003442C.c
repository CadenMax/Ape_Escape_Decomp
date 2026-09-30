#include "ctx.h"
#include "monkey.h"

typedef struct Struct800B4DB8 {
    char pad0[0x24];
    /* 0x24 */ s16 unk24;
    char pad26[2];
    /* 0x28 */ s16 unk28;
    char pad2A[2];
    /* 0x2C */ s16 unk2C;
} Struct800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Weapon_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, SVECTOR *d);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_ThrowCoconut_8003442C(void) {
    SVECTOR pos;
    SVECTOR dir;

    D_800B4DC8_curMonkey->moveTime = D_800B4DC8_curMonkey->moveTime + 1;
    pos.vx = D_800B4DC8_curMonkey->posX;
    pos.vy = D_800B4DC8_curMonkey->posY + 0xC8;
    pos.vz = D_800B4DC8_curMonkey->posZ;
    dir.vx = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    dir.vx = D_800B4DB8_monkeyTarget->unk28 - D_800B4DC8_curMonkey->posY;
    dir.vx = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    Weapon_Spawn_80059324(&pos, D_800B4DC8_curMonkey, 8, &dir);
    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->shotsLeft = D_800B4DC8_curMonkey->shotsLeft - 1;
}
