#include "ctx.h"
#include "monkey.h"

typedef struct Target {
    char pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Target;

extern Monkey *D_800B4DC8_curMonkey;
extern Target *D_800B4DB8_monkeyTarget;
extern u8 D_800AECD4_missileLaunchIdx;

extern s32 Weapon_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, void *d);

void Monkey_SpawnWeapon_80033CEC(s32 kind) {
    SVECTOR pos;
    SVECTOR dir;

    if ((u32) (kind - 3) < 2U) {
        pos.vx = D_800B4DC8_curMonkey->posX;
        pos.vy = D_800B4DC8_curMonkey->posY;
        pos.vz = D_800B4DC8_curMonkey->posZ;
    } else {
        pos.vx = D_800B4DC8_curMonkey->posX;
        pos.vy = D_800B4DC8_curMonkey->posY - 0xC8;
        pos.vz = D_800B4DC8_curMonkey->posZ;
    }
    dir.vx = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    dir.vy = D_800B4DB8_monkeyTarget->unk28 - D_800B4DC8_curMonkey->posY;
    dir.vz = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    if (kind == 6) {
        Weapon_Spawn_80059324(&pos, D_800B4DC8_curMonkey, kind, (void *) (u8) (D_800AECD4_missileLaunchIdx++ % 5));
    } else {
        Weapon_Spawn_80059324(&pos, D_800B4DC8_curMonkey, kind, &dir);
    }
}
