#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since boarding; boardSE stops at 0x21
} Arg0;

typedef struct {
    s16 prevPitch;                      // pitch of SE 0x50AD set last frame
    s16 pitch;                          // pitch of SE 0x50AD (0..0x1FFF), passed to Sound_SetSEPitch_80087D00
} Pair;

extern Game D_800EC410_game;
extern RideSndLoop D_801434C8_boardSE;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern Pair D_800B4E70_rideSEPitch;
extern s16 D_800EC2F8_playerFloorObj;
extern RideCar D_800E7940_rideCar;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern s16 Sound_PlayLoopedAddSlot_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_RideMountUpdate_801411E8(Arg0 *self) {
    RoomObj *e;
    s16 idx;
    s16 state;
    s16 timer;

    idx = self->roomObj;
    state = self->state;
    e = D_800EC410_game.roomObjs + idx;

    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                if (D_800EC2F8_playerFloorObj == idx) {
                    D_800EC410_game.playerMode = 2;
                    e->flags = (e->flags & 0xFFF0) | 2;
                    self->state = 1;
                    D_801434C8_boardSE.handle = Sound_PlayLooped_800879B8(0, 0xAC);
                    D_801434C8_boardSE.active = 1;
                    D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
                    D_801434C0_rideLoopSE_50AD.active = 1;
                    D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
                    D_801434C4_rideLoopSE_50AE.active = 1;
                    D_800B4E70_rideSEPitch.prevPitch = 0x1000;
                    D_800B4E70_rideSEPitch.pitch = 0x1000;
                    D_800E7940_rideCar.prevDist = 0;
                    D_800E7940_rideCar.dist = 0;
                    self->timer = 0;
                }
            }
        }
    } else {
        timer = self->timer + 1;
        self->timer = timer;
        if (timer >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE.handle);
            D_801434C8_boardSE.active = 0;
            D_801434C8_boardSE.handle = -1;
            self->state = 2;
        }
    }
    return 0;
}
