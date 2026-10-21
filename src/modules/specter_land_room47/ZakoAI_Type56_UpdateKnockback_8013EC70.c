#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 start;                          // animTable entry start frame
    u16 unk2;
} Anim;

extern s32 SpecterLand_FightOver_8013D280(void);
extern void ZakoAI_Type56_Remove_8013E88C(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *);
extern void ZakoAI_Type56_SatellitesUpdate_8013E4E0(Zako *);
extern void ZakoAI_Type56_SignalDefeated_8013E864(void);

s32 ZakoAI_Type56_UpdateKnockback_8013EC70(Zako *z) {
    s32 frame;

    if (SpecterLand_FightOver_8013D280() != 0) {
        ZakoAI_Type56_Remove_8013E88C(z);
        return 1;
    }

    if (z->kbMode != 0) {
        frame = z->animFrame - ((Anim *)z->animTable)[z->anim].start;

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->velX = 0;
            z->velZ = 0;
        }

        ZakoAI_Type56_PlaceUpperCollider_8013EC24(z);
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);
        ZakoAI_Type56_SatellitesUpdate_8013E4E0(z);

        if (z->life == 0 && frame == 0x20) {
            ZakoAI_Type56_SignalDefeated_8013E864();
            z->size = 0;
            return 1;
        }

        return 1;
    }

    return 0;
}
