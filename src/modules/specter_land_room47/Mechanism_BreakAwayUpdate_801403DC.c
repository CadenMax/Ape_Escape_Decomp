#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);

// Breaks its room object away (debris, shake, rumble) when its entry is set to state 1; in the running game that happens when type 0x56 is defeated (ledger: 2026-10-08-ingame-tests-round2 L3, defeat56 records). Does nothing while entry 0 is in state 5 or gameMode is 0x13.
// State 2 instead restores its collision and model once Spike is near (0, -0xA00, 0xD00) at y >= -0xC2F.
s32 Mechanism_BreakAwayUpdate_801403DC(Mechanism *e) {
    RoomObj *obj;
    s32 unused[2];

    if (D_800EC410_game.mechanisms->state == 5) {
        return 0;
    }

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        break;
    case 1:
        e->state = 3;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        obj->flags |= 0x8000;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
            Effect_Break_8006AAC0(obj, obj->model, 1);
        }
        break;
    case 2:
        if (Vec_Length_80046638(D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xA00, D_800EC2A0_player.posZ - 0xD00) < 0x9D0) {
            if (D_800EC2A0_player.posY >= -0xC2F) {
                obj->flags &= 0x7FFF;

                if (obj->model >= 0) {
                    D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                }

                e->state = 3;
            }
        }
        break;
    }

    return 0;
}
