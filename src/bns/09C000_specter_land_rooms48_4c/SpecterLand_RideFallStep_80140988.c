#include "ctx.h"
#include "ridecar.h"

extern RideCar D_800E7940_rideCar;

s32 SpecterLand_RideFallStep_80140988(void) {
    s32 vel;

    vel = D_800E7940_rideCar.velY + 0x10;
    D_800E7940_rideCar.offY = D_800E7940_rideCar.offY + vel;
    D_800E7940_rideCar.velY = vel;
    D_800E7940_rideCar.offX = D_800E7940_rideCar.offX + (D_800E7940_rideCar.driftX / 2);
    D_800E7940_rideCar.offZ = D_800E7940_rideCar.offZ + (D_800E7940_rideCar.driftZ / 2);
    return 0;
}
