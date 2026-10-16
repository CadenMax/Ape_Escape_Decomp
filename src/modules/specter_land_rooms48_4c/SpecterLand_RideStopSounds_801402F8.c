#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"

extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern RideCar D_800E7940_rideCar;

extern s32 Sound_StopLoop_800881A8(s32, s32);

// Also zeroes the ride car's offsets, drift, velY and pitch.
s32 SpecterLand_RideStopSounds_801402F8(void) {
    Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
    D_801434C0_rideLoopSE_50AD.active = 0;
    Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
    D_801434C4_rideLoopSE_50AE.active = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    return 0;
}
