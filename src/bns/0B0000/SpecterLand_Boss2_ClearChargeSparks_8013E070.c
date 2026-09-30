#include "ctx.h"

typedef struct Unk8013E070 {
    u8 unk0[6];
    u8 unk6;
    u8 unk7[9];
} Unk8013E070;

extern Unk8013E070 D_80144FD8_chargeSparks[];

void SpecterLand_Boss2_ClearChargeSparks_8013E070(void) {
    s32 i;

    for (i = 0x1F; i >= 0; i--) {
        D_80144FD8_chargeSparks[i].unk6 = 0;
    }
}
