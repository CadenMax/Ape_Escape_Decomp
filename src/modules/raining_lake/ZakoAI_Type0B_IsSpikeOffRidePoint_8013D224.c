#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;
extern s32 D_800EC2C8_playerPosY;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern int abs(int);

s32 ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224(void) {
    s32 result;

    if ((abs(D_800E7860_zakoGen.rideY - D_800EC2C8_playerPosY) >= 0x33) ||
        (result = 0, Player_WithinXZ_80057114(D_800E7860_zakoGen.rideX, D_800E7860_zakoGen.rideZ, 0xFA) == 0)) {
        result = 1;
    }

    return result;
}
