#include "ctx.h"
#include "zako.h"

extern s32 D_80145D20_type1EPhase;
extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type24_InitPoint_801419DC(Zako *);
extern void ZakoAI_Type24_ArmTimer_80141A38(Zako *);
extern void ZakoAI_Type24_Spark_8014198C(Zako *);
extern void ZakoAI_Type24_DrawBolt_8014194C(Zako *);
extern void ZakoAI_Type24_PickStrikePoint_8014183C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type24_Update_80141AE0(Zako *z) {
    u16 rnd;

    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0;
        z->size = 5;
        ZakoAI_Type24_InitPoint_801419DC(z);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (D_80145D20_type1EPhase != 0) {
            ZakoAI_Type24_ArmTimer_80141A38(z);
        }
        break;
    case 2:
        rnd = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = rnd;

        if (((rnd >> 8) % 5) == 0) {
            ZakoAI_Type24_Spark_8014198C(z);
        }

        if (D_80145D20_type1EPhase == 0) {
            z->state = 1;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
            Obj_Countdown_800558AC(z, 4);
            Obj_PlaySE_80055424(z, 0x78);
            ZakoAI_Type24_PickStrikePoint_8014183C(z);
        }
        break;
    case 3:
        if (z->countdown != 0) {
            ZakoAI_Type24_DrawBolt_8014194C(z);
            z->countdown--;
            if (z->countdown == 0) {
                ZakoAI_Type24_ArmTimer_80141A38(z);
            }
        }

        if (D_80145D20_type1EPhase == 0) {
            z->state = 1;
        }
        break;
    }
}
