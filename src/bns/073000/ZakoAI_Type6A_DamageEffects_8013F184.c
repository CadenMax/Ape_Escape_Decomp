#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6A_DamageSpark_8013EF18(Zako *);
extern void ZakoAI_Type6A_DamageSmoke_8013F084(Zako *);
extern void ZakoAI_Type6A_DamageZigzag_8013F01C(Zako *);

void ZakoAI_Type6A_DamageEffects_8013F184(Zako *arg0) {
    u8 temp_v1;

    if (arg0->state == 0xD) {
        return;
    }
    if ((D_800EC410_game.frame & 1) == 0) {
        return;
    }
    temp_v1 = arg0->life;
    if (temp_v1 < 5U) {
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageSmoke_8013F084(arg0);
        ZakoAI_Type6A_DamageSmoke_8013F084(arg0);
        ZakoAI_Type6A_DamageZigzag_8013F01C(arg0);
    } else if (temp_v1 < 0xAU) {
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageSmoke_8013F084(arg0);
        ZakoAI_Type6A_DamageZigzag_8013F01C(arg0);
    } else if (temp_v1 < 0xFU) {
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
        ZakoAI_Type6A_DamageZigzag_8013F01C(arg0);
    } else if (temp_v1 < 0x14U) {
        ZakoAI_Type6A_DamageSpark_8013EF18(arg0);
    }
}
