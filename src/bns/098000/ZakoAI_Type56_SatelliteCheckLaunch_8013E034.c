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

void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Unk8013E034 *sat) {
    s32 ready;
    u8 delay;

    ready = ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(sat);
    if (ready != 0) {
        D_80140CF8_nextSatellite = sat->unk70;
    }
    delay = sat->unk7D;
    if (delay != 0) {
        sat->unk7D = delay - 1;
        return;
    }
    if (ready != 0) {
        ZakoAI_Type56_SatelliteLaunch_8013DFF4(sat);
    }
}
