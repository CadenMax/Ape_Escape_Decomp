#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6B_DamageSpark_8013D73C(Zako *arg0);
extern void ZakoAI_Type6B_DamageSmoke_8013D8A8(Zako *arg0);
extern void ZakoAI_Type6B_DamageZigzag_8013D840(Zako *arg0);

void ZakoAI_Type6B_DamageEffects_8013F718(Zako *arg0) {
    u8 temp;

    if ((arg0->state != 0xD) && (D_800EC410_game.frame & 1)) {
        temp = arg0->life;
        if (temp < 5U) {
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageSmoke_8013D8A8(arg0);
            ZakoAI_Type6B_DamageSmoke_8013D8A8(arg0);
            ZakoAI_Type6B_DamageZigzag_8013D840(arg0);
            ZakoAI_Type6B_DamageZigzag_8013D840(arg0);
            return;
        }
        if (temp < 0xAU) {
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageSmoke_8013D8A8(arg0);
            ZakoAI_Type6B_DamageZigzag_8013D840(arg0);
            return;
        }
        if (temp < 0xFU) {
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6B_DamageZigzag_8013D840(arg0);
            return;
        }
        if (temp < 0x14U) {
            ZakoAI_Type6B_DamageSpark_8013D73C(arg0);
        }
    }
}
