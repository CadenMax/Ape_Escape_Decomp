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

// Breaks its room object away (debris, shake, rumble) when type 0x56 is defeated.
s32 Gimmick_BreakAwayUpdate_801403DC(SpawnEntry *arg0) {
    RoomObj *e;
    s32 unused[2];

    if (D_800EC410_game.spawnEntries->state == 5) {
        return 0;
    }
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        break;
    case 1:
        arg0->state = 3;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        e->flags |= 0x8000;
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0;
            Effect_Break_8006AAC0(e, e->model, 1);
        }
        break;
    case 2:
        if (Vec_Length_80046638(D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xA00, D_800EC2A0_player.posZ - 0xD00) < 0x9D0) {
            if (D_800EC2A0_player.posY >= -0xC2F) {
                e->flags &= 0x7FFF;
                if (e->model >= 0) {
                    D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
                }
                arg0->state = 3;
            }
        }
        break;
    }
    return 0;
}
