#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6A_DamageSmoke_8013EF18(Zako *);
extern void ZakoAI_Type6A_DamagePuffs_8013F084(Zako *);
extern void ZakoAI_Type6A_DamageZigzag_8013F01C(Zako *);

void ZakoAI_Type6A_DamageEffects_8013F184(Zako *z) {
    u8 life;

    if (z->state == 0xD) {
        return;
    }

    if ((D_800EC410_game.frame & 1) == 0) {
        return;
    }

    life = z->life;
    if (life < 5U) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C(z);
    } else if (life < 0xAU) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C(z);
    } else if (life < 0xFU) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C(z);
    } else if (life < 0x14U) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
    }
}
