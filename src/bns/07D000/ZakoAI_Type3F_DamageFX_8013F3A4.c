#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;

extern void ZakoAI_Type3F_DamageSmoke_8013F058(Zako *, s32);
extern void ZakoAI_Type3F_DamageFire_8013F240(Zako *, s32);
extern void ZakoAI_Type3F_DamageSparks_8013F1C0(Zako *);

void ZakoAI_Type3F_DamageFX_8013F3A4(Zako *arg0) {
    u8 temp_v1;

    if ((arg0->state != 0x15) && (D_800EC410_game.frame & 1)) {
        temp_v1 = arg0->life;
        if (temp_v1 < 5U) {
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 1);
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 1);
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 0);
            ZakoAI_Type3F_DamageFire_8013F240(arg0, 1);
            ZakoAI_Type3F_DamageFire_8013F240(arg0, 0);
            ZakoAI_Type3F_DamageSparks_8013F1C0(arg0);
            ZakoAI_Type3F_DamageSparks_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xAU) {
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 1);
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 0);
            ZakoAI_Type3F_DamageFire_8013F240(arg0, 1);
            ZakoAI_Type3F_DamageSparks_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xFU) {
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 1);
            ZakoAI_Type3F_DamageFire_8013F240(arg0, 1);
            return;
        }
        if (temp_v1 < 0x14U) {
            ZakoAI_Type3F_DamageSmoke_8013F058(arg0, 1);
        }
    }
}
