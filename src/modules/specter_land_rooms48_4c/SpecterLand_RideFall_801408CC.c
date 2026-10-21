#include "ctx.h"
#include "ridecar.h"
#include "game.h"

typedef struct Struct801408CC {
    s8 unk00[0x36];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; set to 2 once the fall passes y offset 0x800 (with Game_Transition 0xA)
} Struct801408CC;

extern RideCar D_800E7940_rideCar;
extern Game D_800EC410_game;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);

s32 SpecterLand_RideFall_801408CC(Struct801408CC *self) {
    Pad_Vibrate_8001418C(0, 1, 2);
    D_800E7940_rideCar.velY += 0x10;
    D_800E7940_rideCar.offY += D_800E7940_rideCar.velY;
    D_800E7940_rideCar.offX += D_800E7940_rideCar.driftX / 2;
    D_800E7940_rideCar.offZ += D_800E7940_rideCar.driftZ / 2;

    if (D_800E7940_rideCar.offY >= 0x801) {
        Game_Transition_8005D130(0xA, D_800EC410_game.room, D_800EC410_game.entrance);
        self->rideMode = 2;
    }

    return 0;
}
