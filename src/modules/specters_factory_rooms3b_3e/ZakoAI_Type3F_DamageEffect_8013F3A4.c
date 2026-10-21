#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;

extern void ZakoAI_Type3F_DamageEffect7_8013F058(Zako *, s32);
extern void ZakoAI_Type3F_DamagePuffs_8013F240(Zako *, s32);
extern void ZakoAI_Type3F_DamageSparks_8013F1C0(Zako *);

void ZakoAI_Type3F_DamageEffect_8013F3A4(Zako *z) {
    u8 life;

    if ((z->state != 0x15) && (D_800EC410_game.frame & 1)) {
        life = z->life;
        if (life < 5U) {
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 1);
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 1);
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 0);
            ZakoAI_Type3F_DamagePuffs_8013F240(z, 1);
            ZakoAI_Type3F_DamagePuffs_8013F240(z, 0);
            ZakoAI_Type3F_DamageSparks_8013F1C0(z);
            ZakoAI_Type3F_DamageSparks_8013F1C0(z);
            return;
        }

        if (life < 0xAU) {
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 1);
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 0);
            ZakoAI_Type3F_DamagePuffs_8013F240(z, 1);
            ZakoAI_Type3F_DamageSparks_8013F1C0(z);
            return;
        }

        if (life < 0xFU) {
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 1);
            ZakoAI_Type3F_DamagePuffs_8013F240(z, 1);
            return;
        }

        if (life < 0x14U) {
            ZakoAI_Type3F_DamageEffect7_8013F058(z, 1);
        }
    }
}
