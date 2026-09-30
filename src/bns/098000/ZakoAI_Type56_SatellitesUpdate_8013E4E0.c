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

void ZakoAI_Type56_SatellitesUpdate_8013E4E0(void *boss) {
    s32 i;
    Unk8013E730 *sat;
    u16 frame;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        sat = &D_80140A60_satellites[i];
        if (sat->unk73 != 0) {
            switch (sat->unk72) {
            case 1:
                ZakoAI_Type56_SatelliteFollow_8013DF10(sat, boss);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                ZakoAI_Type56_SatelliteCheckLaunch_8013E034(sat, boss);
                break;
            case 2:
                if (sat->unk7D != 0) {
                    sat->unk7D = sat->unk7D - 1;
                } else {
                    ZakoAI_Type56_SatelliteExplode_8013E3B8(sat);
                }
                frame = sat->unk5C;
                if (frame == sat->unk74[sat->unk71].unk2) {
                    sat->unk5C = frame - 1;
                }
                ZakoAI_Type56_SatelliteChase_8013E1A4(sat);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                break;
            }
            ZakoAI_Type56_SatelliteStepAnim_8013DD64(sat);
            if (sat->unk73 != 0) {
                if (Obj_IsOffscreen_80051430(&sat->unk24, 0, 0) == 0) {
                    ZakoAI_Type56_SatelliteDraw_8013DAC8(sat, sat->unk73, &sat->unk7C);
                    if (sat->unk72 == 2) {
                        ZakoAI_Type56_SatelliteTrail_8013DCC4(sat);
                    }
                }
            }
        }
    }
}
