#include "ctx.h"

typedef struct Unk8013E034 {
    u8 unk00[0x70];
    u8 unk70;
    u8 unk71[0xC];
    u8 unk7D;
} Unk8013E034;

extern s32 D_80140CF8_nextSatellite;
extern s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Unk8013E034 *arg0);
extern void ZakoAI_Type56_SatelliteLaunch_8013DFF4(Unk8013E034 *arg0);

void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Unk8013E034 *arg0) {
    s32 temp_v0;
    u8 temp;

    temp_v0 = ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(arg0);
    if (temp_v0 != 0) {
        D_80140CF8_nextSatellite = arg0->unk70;
    }
    temp = arg0->unk7D;
    if (temp != 0) {
        arg0->unk7D = temp - 1;
        return;
    }
    if (temp_v0 != 0) {
        ZakoAI_Type56_SatelliteLaunch_8013DFF4(arg0);
    }
}
