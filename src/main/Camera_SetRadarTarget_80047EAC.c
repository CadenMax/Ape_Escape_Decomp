#include "ctx.h"

typedef struct UnkStruct800F51E0 {
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1C;
} UnkStruct800F51E0;

extern UnkStruct800F51E0 D_800F51E0_gadgets;
extern s32 D_800B4E04_radarTarget;
extern s32 Radar_CloseUpAvailable_8004690C(void);

void Camera_SetRadarTarget_80047EAC(void) {
    if ((Radar_CloseUpAvailable_8004690C() == 0) || (D_800F51E0_gadgets.unk1C == 0)) {
        D_800B4E04_radarTarget = 0;
        return;
    }
    D_800B4E04_radarTarget = D_800F51E0_gadgets.unk18;
}
