#include "ctx.h"
#include "zako.h"

extern s32 D_80145D24_type1EPowerTimer;
extern void ZakoAI_Type1E_RandomSE5B_801405BC(Zako *, s32);
extern void ZakoAI_Type1E_PowerArcs_80140610(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s32, s32, s32);
extern void ZakoAI_Type1E_FlickerModel_80140554(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type1E_UpdatePower_80140778(Zako *z) {
    u8 state;

    if (D_80145D24_type1EPowerTimer != 0) {
        ZakoAI_Type1E_RandomSE5B_801405BC(z, 0xF);
        ZakoAI_Type1E_PowerArcs_80140610(z, D_80145D24_type1EPowerTimer < 0x1E);
        D_80145D24_type1EPowerTimer -= 1;

        if (z->state != 8) {
            if (Zako_PopHitResult_8005830C(z, 0) == 6) {
                if (z->state != 3) {
                    D_80145D24_type1EPowerTimer = 0x1F;
                    z->state = 8;
                    z->anim = 0xA;
                    z->animFrame = z->animTable[0x14];
                    Obj_PlaySE_80055424(z, 0xB5);
                }
            } else {
                z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xFA, z->posX, (s16)(z->posY - 0x15E), (s16)z->posZ, 0x401, 0x203);
            }
        }

        if (D_80145D24_type1EPowerTimer != 0) {
            state = z->state;
            if ((state == 3) || (state == 8)) {
                ZakoAI_Type1E_FlickerModel_80140554(z);
                return;
            }
        }

        Zako_SetTypeModel_80052058(z, 0x1E);
        Obj_Countdown_800558AC(z, 0x78);
    }
}
