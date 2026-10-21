#include "ctx.h"
#include "amusec1boss.h"

extern s32 D_80140CF4_satelliteCount;
extern Type56Satellite D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteFollow_8013DF10(Type56Satellite *, void *);
extern void ZakoAI_Type56_SatelliteCheckHit_8013E44C(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Type56Satellite *, void *);
extern void ZakoAI_Type56_SatelliteExplode_8013E3B8(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteChase_8013E1A4(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteStepAnim_8013DD64(Type56Satellite *);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void ZakoAI_Type56_SatelliteDraw_8013DAC8(Type56Satellite *, u8, void *);
extern void ZakoAI_Type56_SatelliteTrail_8013DCC4(Type56Satellite *);

void ZakoAI_Type56_SatellitesUpdate_8013E4E0(void *boss) {
    s32 i;
    Type56Satellite *sat;
    u16 frame;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        sat = &D_80140A60_satellites[i];
        if (sat->size != 0) {
            switch (sat->state) {
            case 1:
                ZakoAI_Type56_SatelliteFollow_8013DF10(sat, boss);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                ZakoAI_Type56_SatelliteCheckLaunch_8013E034(sat, boss);
                break;
            case 2:
                if (sat->timer != 0) {
                    sat->timer = sat->timer - 1;
                } else {
                    ZakoAI_Type56_SatelliteExplode_8013E3B8(sat);
                }

                frame = sat->animFrame;
                if (frame == sat->anims[sat->anim].end) {
                    sat->animFrame = frame - 1;
                }

                ZakoAI_Type56_SatelliteChase_8013E1A4(sat);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                break;
            }

            ZakoAI_Type56_SatelliteStepAnim_8013DD64(sat);

            if (sat->size != 0) {
                if (Obj_IsOffscreen_80051430(&sat->posX, 0, 0) == 0) {
                    ZakoAI_Type56_SatelliteDraw_8013DAC8(sat, sat->size, &sat->unk7C);

                    if (sat->state == 2) {
                        ZakoAI_Type56_SatelliteTrail_8013DCC4(sat);
                    }
                }
            }
        }
    }
}
