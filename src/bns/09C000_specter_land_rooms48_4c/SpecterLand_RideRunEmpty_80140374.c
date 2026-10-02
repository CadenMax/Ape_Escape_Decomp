#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"

typedef struct Entity {
    u8 pad0[0x18];
    u16 flags;                          // 0x18 RoomObj.flags
    u8 pad1A[0x1C];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; 4 = runs without the player
} Entity;

extern s16 Sound_PlayLoopedTracked_80088590(s32 arg0, s32 arg1);
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern RideCar D_800E7940_rideCar;
extern s16 D_800B4E70_rideSEPitch[2];

s16 SpecterLand_RideRunEmpty_80140374(Entity *e) {
    e->rideMode = 4;
    e->flags = (e->flags & 0xFFF0) | 2;
    D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
    D_801434C0_rideLoopSE_50AD.active = 1;
    D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
    D_801434C4_rideLoopSE_50AE.active = 1;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    D_800E7940_rideCar.prevDist = 0;
    D_800B4E70_rideSEPitch[0] = 0x1000;
    D_800B4E70_rideSEPitch[1] = 0x1000;
    return D_801434C0_rideLoopSE_50AD.handle;
}
