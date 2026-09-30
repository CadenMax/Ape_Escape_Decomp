#include "ctx.h"
#include "ridecar.h"

typedef struct Unk801434C0 {
    s16 unk0;
    s16 unk2;
} Unk801434C0;

extern Unk801434C0 D_801434C0_rollSEA;
extern Unk801434C0 D_801434C4_rollSEB;
extern RideCar D_800E7940_rideCar;

extern s32 Sound_StopLoop_800881A8(s32, s32);

s32 SpecterLand_RideStopSounds_801402F8(void) {
    Sound_StopLoop_800881A8(0x50AD, D_801434C0_rollSEA.unk0);
    D_801434C0_rollSEA.unk2 = 0;
    Sound_StopLoop_800881A8(0x50AE, D_801434C4_rollSEB.unk0);
    D_801434C4_rollSEB.unk2 = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    return 0;
}
