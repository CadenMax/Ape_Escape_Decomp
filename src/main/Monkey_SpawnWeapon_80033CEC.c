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
extern u8 D_800AECD4;

extern s32 Weapon_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, void *d);

void Monkey_SpawnWeapon_80033CEC(s32 arg0) {
    SVECTOR sp10;
    SVECTOR sp18;

    if ((u32) (arg0 - 3) < 2U) {
        sp10.vx = D_800B4DC8_curMonkey->posX;
        sp10.vy = D_800B4DC8_curMonkey->posY;
        sp10.vz = D_800B4DC8_curMonkey->posZ;
    } else {
        sp10.vx = D_800B4DC8_curMonkey->posX;
        sp10.vy = D_800B4DC8_curMonkey->posY - 0xC8;
        sp10.vz = D_800B4DC8_curMonkey->posZ;
    }
    sp18.vx = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    sp18.vy = D_800B4DB8_monkeyTarget->unk28 - D_800B4DC8_curMonkey->posY;
    sp18.vz = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    if (arg0 == 6) {
        Weapon_Spawn_80059324(&sp10, D_800B4DC8_curMonkey, arg0, (void *) (u8) (D_800AECD4++ % 5));
    } else {
        Weapon_Spawn_80059324(&sp10, D_800B4DC8_curMonkey, arg0, &sp18);
    }
}
