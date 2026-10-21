#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC388_playerCookies;
extern RideCar D_800E7940_rideCar;
extern s32 D_800E7948_rideCarOffY;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern s16 D_801434CC_crashed;
extern s16 D_801434CE_crashPitch;
extern s16 D_801434D0_crashRoll;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Game_PlayerInControl_8005DCA8(Game *);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Player_Damage_8005E720(s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Cd_PlayXA_80011F6C(s32);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, RoomObj *);

// An obstacle on the ride's track: when the node counter reaches unk8 while the car is less than 0x100 up (rideCarOffY >= -0xFF, so early in a hop it still hits) and the player is in control: Player_Damage(1), then SE 0x8B, or at 0 cookies Game_Transition(0xA), XA 0xD or 0xF and the crash (spinning car). Either way room object unkA's model is hidden with effect 0x102 and SE 0x4D/0x5F.
s32 Mechanism_RideObstacleUpdate_801415E0(Mechanism *self) {
    RoomObj *obj;
    s16 mdl;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        if ((obj->unk32 == self->unk8) && (D_800E7948_rideCarOffY >= -0xFF) && (Game_PlayerInControl_8005DCA8(&D_800EC410_game) != 0)) {
            Pad_Vibrate_8001418C(0, 1, 3);
            Camera_Shake_80048A20(1);
            Player_Damage_8005E720(1);

            if (D_800EC388_playerCookies <= 0) {
                self->state = 1;
                self->unk6 = 0;
                Game_Transition_8005D130(0xA, D_800EC410_game.room, D_800EC410_game.entrance);

                if (D_800EC410_game.frame & 1) {
                    Cd_PlayXA_80011F6C(0xD);
                } else {
                    Cd_PlayXA_80011F6C(0xF);
                }

                D_801434CC_crashed = 1;
                D_801434CE_crashPitch = 0;
                D_801434D0_crashRoll = 0;

                if (D_800E7940_rideCar.offY < 0) {
                    D_800E7940_rideCar.velY -= 0x80;
                } else {
                    D_800E7940_rideCar.velY = -0x80;
                    D_800E7940_rideCar.offY = -0x80;

                    if (D_801434C0_rideLoopSE_50AD.active != 0) {
                        Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                        D_801434C0_rideLoopSE_50AD.active = 0;
                    }

                    if (D_801434C4_rideLoopSE_50AE.active != 0) {
                        Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                        D_801434C4_rideLoopSE_50AE.active = 0;
                    }
                }
            } else {
                Sound_PlaySE_800878D0(0x8B);
            }

            obj = &D_800EC410_game.roomObjs[self->unkA];
            mdl = obj->model;
            if (mdl >= 0) {
                D_800B4E24_roomModels[mdl].areaMask = 0;
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }
        break;
    case 1:
        if ((++self->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);

            if (obj->model >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }

        if (self->unk6 >= 0x1F) {
            self->state = 2;
        }

        if (D_800E7940_rideCar.offY == 0) {
            D_800E7940_rideCar.velY = -0x80;
            D_800E7940_rideCar.offY = -0x80;

            if (D_801434C0_rideLoopSE_50AD.active != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                D_801434C0_rideLoopSE_50AD.active = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                D_801434C4_rideLoopSE_50AE.active = 0;
            }
        }
        break;
    case 2:
        if ((++self->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);

            if (obj->model >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }

        if (D_800E7940_rideCar.offY == 0) {
            D_800E7940_rideCar.velY = -0x80;
            D_800E7940_rideCar.offY = -0x80;

            if (D_801434C0_rideLoopSE_50AD.active != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                D_801434C0_rideLoopSE_50AD.active = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                D_801434C4_rideLoopSE_50AE.active = 0;
            }
        }
        break;
    }

    return 0;
}
