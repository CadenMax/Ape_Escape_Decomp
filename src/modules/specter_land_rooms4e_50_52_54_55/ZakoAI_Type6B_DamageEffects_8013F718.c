#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6B_DamageSmoke_8013D73C(Zako *arg0);
extern void ZakoAI_Type6B_DamagePuffs_8013D8A8(Zako *arg0);
extern void ZakoAI_Type6B_DamageZigzag_8013D840(Zako *arg0);

void ZakoAI_Type6B_DamageEffects_8013F718(Zako *z) {
    u8 life;

    if ((z->state != 0xD) && (D_800EC410_game.frame & 1)) {
        life = z->life;
        if (life < 5U) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamageZigzag_8013D840(z);
            ZakoAI_Type6B_DamageZigzag_8013D840(z);
            return;
        }

        if (life < 0xAU) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamageZigzag_8013D840(z);
            return;
        }

        if (life < 0xFU) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageZigzag_8013D840(z);
            return;
        }

        if (life < 0x14U) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
        }
    }
}
