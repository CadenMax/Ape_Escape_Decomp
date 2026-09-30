#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"

extern RideSndLoop D_801434C0_rollSEA;
extern RideSndLoop D_801434C4_rollSEB;
extern RideCar D_800E7940_rideCar;

extern s32 Sound_StopLoop_800881A8(s32, s32);

s32 SpecterLand_RideStopSounds_801402F8(void) {
    Sound_StopLoop_800881A8(0x50AD, D_801434C0_rollSEA.handle);
    D_801434C0_rollSEA.active = 0;
    Sound_StopLoop_800881A8(0x50AE, D_801434C4_rollSEB.handle);
    D_801434C4_rollSEB.active = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    return 0;
}
