#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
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

s32 ZakoAI_Type56_UpdateKnockback_8013EC70(Zako *arg0) {
    s32 temp_s1;

    if (SpecterLand_FightOver_8013D280() != 0) {
        ZakoAI_Type56_Remove_8013E88C(arg0);
        return 1;
    }
    if (arg0->kbMode != 0) {
        temp_s1 = arg0->animFrame - ((Anim *)arg0->animTable)[arg0->anim].unk0;
        if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
            arg0->velX = 0;
            arg0->velZ = 0;
        }
        ZakoAI_Type56_PlaceUpperCollider_8013EC24(arg0);
        Zako_StepOrbitAngle_80055A08(arg0, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(arg0);
        ZakoAI_Type56_SatellitesUpdate_8013E4E0(arg0);
        if (arg0->life == 0 && temp_s1 == 0x20) {
            ZakoAI_Type56_SignalDefeated_8013E864();
            arg0->size = 0;
            return 1;
        }
        return 1;
    }
    return 0;
}
