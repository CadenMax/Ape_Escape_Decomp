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

void ZakoAI_Type24_Update_80141AE0(Zako *arg0) {
    u16 temp;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0;
        arg0->size = 5;
        ZakoAI_Type24_InitPoint_801419DC(arg0);
        arg0->flags.w |= 8;
    }

    switch (arg0->state) {
    case 1:
        if (D_80145D20_type1EPhase != 0) {
            ZakoAI_Type24_ArmTimer_80141A38(arg0);
        }
        break;
    case 2:
        temp = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = temp;
        if (((temp >> 8) % 5) == 0) {
            ZakoAI_Type24_Spark_8014198C(arg0);
        }
        if (D_80145D20_type1EPhase == 0) {
            arg0->state = 1;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 3;
            Obj_Countdown_800558AC(arg0, 4);
            Obj_PlaySE_80055424(arg0, 0x78);
            ZakoAI_Type24_PickStrikePoint_8014183C(arg0);
        }
        break;
    case 3:
        if (arg0->countdown != 0) {
            ZakoAI_Type24_DrawBolt_8014194C(arg0);
            arg0->countdown--;
            if (arg0->countdown == 0) {
                ZakoAI_Type24_ArmTimer_80141A38(arg0);
            }
        }
        if (D_80145D20_type1EPhase == 0) {
            arg0->state = 1;
        }
        break;
    }
}
