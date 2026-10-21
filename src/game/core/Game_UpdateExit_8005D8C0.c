#include "ctx.h"
#include "cd.h"
#include "player.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800EC2FE_playerState;
extern CdManager D_800E3950_cd;
extern Player D_800EC2A0_player;

extern void Game_Transition_8005D130(s32, s32, s32);
extern void Cd_Manage_800125B8(void);
extern s32 Room_CheckTriggerZones_80010D80(s32);
extern s32 Load_RoomStartSector_80010D04(s32);
extern void Transition_SwapAndWipe_8007A1AC(void);
extern s32 Load_Poll_800116C0(void);
extern void Transition_ArrivalUpdate_80095020(void);
extern void Transition_StageStartUpdate_80095110(void);
extern void Transition_StageClearUpdate_80095544(void);
extern void Transition_LeaveStageUpdate_800955A4(void);
extern void Transition_LeaveStageEnd_800956A8(void);

s32 Game_UpdateExit_8005D8C0(void) {
    u16 st;
    s32 flags;
    s32 r;
    s32 t;

    st = D_800EC410_game.transitionReq.h & 0xFF;
    if (st >= 3 && st <= 5) {
        if (D_800EC2FE_playerState == 0x23 || D_800EC2FE_playerState == 0x4A || D_800EC2FE_playerState == 0x2D)
            Game_Transition_8005D130(10, D_800EC410_game.room, D_800EC410_game.entrance);
    }

    Cd_Manage_800125B8();
    st = D_800EC410_game.transitionReq.h;
    if ((st & 0xC000) && D_800E3950_cd.state == 0) {
        D_800E3950_cd.exitPending = -1;
        D_800E3950_cd.seekSector = -1;
        D_800E3950_cd.loadPhase = 0;
        D_800EC410_game.transitionReq.h = st & 0x7FFF;
    }

    flags = D_800EC410_game.transitionReq.h & 0x6000;

    switch (D_800EC410_game.transitionReq.h & 0xFF) {
    case 3:
        r = Room_CheckTriggerZones_80010D80(0);
        if (r >= 0) {
            if (D_800E3950_cd.exitPending < 0) {
                D_800E3950_cd.exitPending = 0;
                D_800E3950_cd.exitZone = r;

                if (D_800E3950_cd.seekSector == Load_RoomStartSector_80010D04(r >> 8))
                    Game_Transition_8005D130(flags | 5, r >> 8, r & 0xFF);
                else
                    Game_Transition_8005D130(flags | 4, r >> 8, r & 0xFF);
            }
        } else {
            D_800E3950_cd.exitPending = -1;
        }
        break;
    case 4:
        r = Room_CheckTriggerZones_80010D80(0);
        if (r < 0 || D_800E3950_cd.exitZone != r) {
            D_800E3950_cd.exitPending = -1;
            Game_Transition_8005D130(flags | 3, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }

        if (Room_CheckTriggerZones_80010D80(1) >= 0) {
            D_800EC410_game.freezeFlags = -1;
            D_800EC2A0_player.moveZ = 0;
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.moveX = 0;
        }

        if (D_800E3950_cd.state != 0)
            break;

        if (D_800E3950_cd.pos == D_800E3950_cd.seekPos) {
            D_800E3950_cd.loadPhase = 0;
            D_800E3950_cd.seekSector = Load_RoomStartSector_80010D04(r >> 8);
            Game_Transition_8005D130(flags | 5, r >> 8, r & 0xFF);
        } else {
            D_800E3950_cd.exitPending = 0;
            Game_Transition_8005D130(flags | 4, r >> 8, r & 0xFF);
        }
        break;
    case 5:
        r = Room_CheckTriggerZones_80010D80(0);
        if (r < 0 || D_800E3950_cd.exitZone != r) {
            D_800E3950_cd.exitPending = -1;
            Game_Transition_8005D130(flags | 3, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }

        r = Room_CheckTriggerZones_80010D80(1);
        if (r < 0)
            break;
        D_800E3950_cd.exitDest = r;
        Game_Transition_8005D130(6, r >> 8, r & 0xFF);
        break;
    case 6:
        D_800EC410_game.transitionTimer++;
        Transition_SwapAndWipe_8007A1AC();

        switch (D_800E3950_cd.loadPhase) {
        case 0:
        case 1:
            if (Load_Poll_800116C0() < 0)
                D_800E3950_cd.loadPhase = 2;
            break;
        case 2:
            t = D_800E3950_cd.exitDest;
            Game_Transition_8005D130(2, t >> 8, t & 0xFF);
            D_800E3950_cd.exitPending = -1;
            D_800E3950_cd.loadPhase = 0;
            D_800E3950_cd.seekSector = -1;
            break;
        }
        break;
    case 24:
        Transition_ArrivalUpdate_80095020();
        break;
    case 25:
        Transition_StageStartUpdate_80095110();
        break;
    case 18:
        Transition_StageClearUpdate_80095544();
        break;
    case 19:
        Transition_LeaveStageUpdate_800955A4();
        break;
    case 20:
        D_800EC2A0_player.flags |= 0x20;

        if (D_800E3950_cd.state == 0)
            Transition_LeaveStageEnd_800956A8();
        break;
    case 1:
    case 33:
        break;
    }

    return 0;
}
