#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;

void ZakoAI_Type6C_DamageSpark_8013D73C(Zako *arg0);
void ZakoAI_Type6C_DamageSmoke_8013D8A8(Zako *arg0);
void ZakoAI_Type6C_DamageZigzag_8013D840(Zako *arg0);

void ZakoAI_Type6C_DamageEffects_8013EC44(Zako *arg0) {
    u8 temp;

    if (D_800EC410_game.frame & 1) {
        temp = arg0->life;
        if (temp < 5) {
            ZakoAI_Type6C_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6C_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6C_DamageSmoke_8013D8A8(arg0);
            ZakoAI_Type6C_DamageSmoke_8013D8A8(arg0);
            ZakoAI_Type6C_DamageZigzag_8013D840(arg0);
        } else if (temp < 0xA) {
            ZakoAI_Type6C_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6C_DamageSpark_8013D73C(arg0);
            ZakoAI_Type6C_DamageZigzag_8013D840(arg0);
        } else if (temp < 0xF) {
            ZakoAI_Type6C_DamageSpark_8013D73C(arg0);
        }
    }
}
