#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 prevPitch;                      // pitch of SE 0x50AD set last frame
    s16 pitch;                          // pitch of SE 0x50AD (0..0x1FFF), passed to Sound_SetSEPitch_80087D00
} Pair;

extern Game D_800EC410_game;
extern RideCar D_800E7940_rideCar;
extern Pair D_800B4E70_rideSEPitch;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern RideSndLoop D_801434C8_boardSE;
extern s16 D_801434CC_crashed;
extern s16 D_801434CE_crashPitch;
extern s16 D_801434D0_crashRoll;
extern s16 D_801434D2_noHop;

extern s32 Sound_FindLoopHandle_80088358(s32);
extern s32 Sound_PlayLoopedAddSlot_80088590(s32, s32);
extern void SpecterLand_RideReadMarkers_801409E8(RoomObj *, s32 *, RideCar *, void *);

// Kind-13 room object setup (from RoomObjs_Init). Rooms 0x49, 0x4A and 0x4B (entrance 0) start already riding. Clears the ride state block D_800E7940_rideCar and reads the 'P'/'S'/'E' markers.
s32 SpecterLand_RideInit_8013FC00(s32 objIdx) {
    s16 handle;

    if (D_800EC410_game.transitionReq.b == 1) {
        D_801434C0_rideLoopSE_50AD.handle = -1;
        D_801434C0_rideLoopSE_50AD.active = 0;
        D_801434C4_rideLoopSE_50AE.handle = -1;
        D_801434C4_rideLoopSE_50AE.active = 0;
        D_800B4E70_rideSEPitch.prevPitch = 0x1000;
        D_800B4E70_rideSEPitch.pitch = 0x1000;
        D_800E7940_rideCar.prevDist = 0;
        D_800E7940_rideCar.dist = 0;
    } else {
        handle = Sound_FindLoopHandle_80088358(0x50AD);
        D_801434C0_rideLoopSE_50AD.handle = handle;
        if (handle >= 0) {
            D_801434C0_rideLoopSE_50AD.active = 1;
        } else {
            D_801434C0_rideLoopSE_50AD.active = 0;
        }

        handle = Sound_FindLoopHandle_80088358(0x50AE);
        D_801434C4_rideLoopSE_50AE.handle = handle;
        if (handle >= 0) {
            D_801434C4_rideLoopSE_50AE.active = 1;
        } else {
            D_801434C4_rideLoopSE_50AE.active = 0;
        }
    }

    D_801434C8_boardSE.handle = -1;
    D_801434C8_boardSE.active = 0;

    if ((D_800EC410_game.room == 0x49) || (D_800EC410_game.room == 0x4A) ||
        ((D_800EC410_game.room == 0x4B) && (D_800EC410_game.entrance == 0))) {
        D_800EC410_game.playerMode = 2;

        if (D_801434C0_rideLoopSE_50AD.handle < 0) {
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
        }

        if (D_801434C4_rideLoopSE_50AE.handle < 0) {
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
        }
    }

    D_801434CC_crashed = 0;
    D_801434CE_crashPitch = 0;
    D_800EC410_game.roomObjs[objIdx].unk32 = D_800EC410_game.roomObjs[objIdx].phase;
    D_801434D0_crashRoll = 0;
    D_800EC410_game.roomObjs[objIdx].unk34 = 0;
    D_801434D2_noHop = 0;
    D_800EC410_game.roomObjs[objIdx].unk36 = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    D_800E7940_rideCar.markS = 0;
    D_800E7940_rideCar.markE = 0xFFFF;
    D_800E7940_rideCar.branchState = -1;
    SpecterLand_RideReadMarkers_801409E8(&D_800EC410_game.roomObjs[objIdx], &D_800E7940_rideCar.branchStart, &D_800E7940_rideCar, (u8 *)&D_800EC410_game + 0x8000);
    return 0;
}
