#include "ctx.h"
#include "zako.h"

extern s32 D_80145D24_type1EPowerTimer;
extern void ZakoAI_Type1E_SparkSE_801405BC(Zako *, s32);
extern void ZakoAI_Type1E_PowerArcs_80140610(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s32, s32, s32);
extern void ZakoAI_Type1E_FlickerModel_80140554(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type1E_UpdatePower_80140778(Zako *arg0) {
    u8 temp_v1;

    if (D_80145D24_type1EPowerTimer != 0) {
        ZakoAI_Type1E_SparkSE_801405BC(arg0, 0xF);
        ZakoAI_Type1E_PowerArcs_80140610(arg0, D_80145D24_type1EPowerTimer < 0x1E);
        D_80145D24_type1EPowerTimer -= 1;
        if (arg0->state != 8) {
            if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
                if (arg0->state != 3) {
                    D_80145D24_type1EPowerTimer = 0x1F;
                    arg0->state = 8;
                    arg0->anim = 0xA;
                    arg0->animFrame = arg0->animTable[0x14];
                    Obj_PlaySE_80055424(arg0, 0xB5);
                }
            } else {
                arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xFA, arg0->posX, (s16)(arg0->posY - 0x15E), (s16)arg0->posZ, 0x401, 0x203);
            }
        }
        if (D_80145D24_type1EPowerTimer != 0) {
            temp_v1 = arg0->state;
            if ((temp_v1 == 3) || (temp_v1 == 8)) {
                ZakoAI_Type1E_FlickerModel_80140554(arg0);
                return;
            }
        }
        Zako_LoadModel_80052058(arg0, 0x1E);
        Obj_Countdown_800558AC(arg0, 0x78);
    }
}
