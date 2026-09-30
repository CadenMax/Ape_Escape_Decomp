#include "ctx.h"

typedef struct Unk74Entry {
    u16 unk0;
    u16 unk2;
} Unk74Entry;

typedef struct Unk8013E730 {
    u8 unk00[0x24];
    u8 unk24[0x38];
    u16 unk5C;
    u8 unk5E[0x13];
    u8 unk71;
    u8 unk72;
    u8 unk73;
    Unk74Entry *unk74;
    u8 unk78[4];
    u8 unk7C;
    u8 unk7D;
    u8 unk7E[6];
} Unk8013E730;

extern s32 D_80140CF4_satelliteCount;
extern Unk8013E730 D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteFollow_8013DF10(Unk8013E730 *, void *);
extern void ZakoAI_Type56_SatelliteCheckHit_8013E44C(Unk8013E730 *);
extern void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Unk8013E730 *, void *);
extern void ZakoAI_Type56_SatelliteExplode_8013E3B8(Unk8013E730 *);
extern void ZakoAI_Type56_SatelliteChase_8013E1A4(Unk8013E730 *);
extern void ZakoAI_Type56_SatelliteStepAnim_8013DD64(Unk8013E730 *);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void ZakoAI_Type56_SatelliteDraw_8013DAC8(Unk8013E730 *, u8, void *);
extern void ZakoAI_Type56_SatelliteTrail_8013DCC4(Unk8013E730 *);

void ZakoAI_Type56_SatellitesUpdate_8013E4E0(void *arg0) {
    s32 i;
    Unk8013E730 *sp;
    u16 temp;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        sp = &D_80140A60_satellites[i];
        if (sp->unk73 != 0) {
            switch (sp->unk72) {
            case 1:
                ZakoAI_Type56_SatelliteFollow_8013DF10(sp, arg0);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sp);
                ZakoAI_Type56_SatelliteCheckLaunch_8013E034(sp, arg0);
                break;
            case 2:
                if (sp->unk7D != 0) {
                    sp->unk7D = sp->unk7D - 1;
                } else {
                    ZakoAI_Type56_SatelliteExplode_8013E3B8(sp);
                }
                temp = sp->unk5C;
                if (temp == sp->unk74[sp->unk71].unk2) {
                    sp->unk5C = temp - 1;
                }
                ZakoAI_Type56_SatelliteChase_8013E1A4(sp);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sp);
                break;
            }
            ZakoAI_Type56_SatelliteStepAnim_8013DD64(sp);
            if (sp->unk73 != 0) {
                if (Obj_IsOffscreen_80051430(&sp->unk24, 0, 0) == 0) {
                    ZakoAI_Type56_SatelliteDraw_8013DAC8(sp, sp->unk73, &sp->unk7C);
                    if (sp->unk72 == 2) {
                        ZakoAI_Type56_SatelliteTrail_8013DCC4(sp);
                    }
                }
            }
        }
    }
}
