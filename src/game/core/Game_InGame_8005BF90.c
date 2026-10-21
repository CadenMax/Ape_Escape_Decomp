#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "gadget.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 D_800A8B38_demoPlaying;
extern u8 D_800AFC40_strDemo[];
extern Gadgets D_800F51E0_gadgets;
extern void (*D_800B4E8C_boatIdleCb)(s32);
extern void (*D_800B4E90_tankIdleCb)(s32);
extern s32 D_800F5B50_rcCarActive;
extern s32 D_800B9870_frameTime;
extern u32 D_800EC2F0_playerContact;
extern Pad D_800E53E0_pad;

extern void Gfx_ResetScreen_8005BF10(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Gfx_ResetFlip_8005DE10(void);
extern void Pad_Update_80013254(s32);
extern void Game_UpdateExit_8005D8C0(void);
extern s32 Pause_Update_80082268(void);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugMenu_Run_8007D590(void);
extern void MessageWindow_Update_8008E02C(void);
extern void Cutscene_UpdateInGame_8009B8DC(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Transition_Update_80079B70(void);
extern void Font_DrawString_8008231C(void *, s32, s32, s32);
extern void Camera_Update_80047BF0(void);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Player_Draw_80063688(void);
extern void Player_Update_800607E0(void);
extern void Vehicle_UpdateRemount_8009B7A8(void);
extern void RCCar_Update_80099588(void);
extern void RCCar_Draw_80099BC0(void);
extern void Projectiles_UpdateAll_80084B70(void);
extern void Zako_Update_80050C54(void);
extern void Monkeys_Update_80042E38(void);
extern void Boss_Update_8005AD08(void);
extern void RoomGrid_Draw_80043AAC(void);
extern void Items_UpdateAndDraw_80084668(void);
extern void MessageObj_DrawAll_80071A58(void);
extern void RoomModels_Draw_80016F54(void);
extern void Effects_Update_80069C4C(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void Countdown_Draw_800984C8(void);
extern void RoomObjs_Update_80088B98(void);
extern void Mechanisms_UpdateRoom_8005B6AC(void);
extern void Player_UpdateEyes_80067B50(void);
extern void Collision_Update_800724DC(void);
extern void Sound_UpdateLoops_80086944(void);
extern void Hud_Draw_8005E120(void);
extern void Vram_AnimateTextures_80069258(void);
extern s32 VSync(s32);
extern s32 Game_PlayerInControl_8005DCA8(void);
extern s32 EventCam_IsPlaying_8004D124(void);
extern void Pause_StopSounds_8007298C(void);
extern void Pause_Open_8007F5CC(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void DrawSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(u32 *);
extern s32 Pause_GetState_8007F634(void);
extern void Gfx_QueueFlip_8005DF10(void *, void *, u32 *, s32);
extern void Gfx_WaitFlip_8005DEBC(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Gadget_RestoreLoadout_8007CA70(void);
extern void Save_SetRaceResult_800964BC(s32, s32);
extern void Sound_StartBGM_80087534(void);
extern void Save_UpdateBestTime_800962B0(void);
extern void Save_Commit_80095C1C(void);
extern s32 Stage_IsTimed_80097758(void);
extern void Save_StoreFlags_80095DCC(void);
extern void Minigame_Run_80011A2C(s32);
extern void Save_PackHeader_80095E24(void);
extern void Training_Complete_80097900(void);
extern void Training_ExitRoom_800979DC(void);
extern u16 Stage_FirstRoom_8009772C(s32);
extern void Cd_ReadFile_800112E4(s32, s32);
extern void Cd_Sync_8001256C(s32);
extern void Sound_LoadBank_80086D84(s32);
extern void Load_StartTable_80011104(s32, s32);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

// Handler for every in-game mode (0xB stage, 0xD Time Station, 0x11, 0x13 time
// attack, 0x18 Buzz Attack race, 0x22, 0x24 demo); DemoRoom_Main (bns.0D9000) also calls it. Enters room
// D_800EC410_game+0x812E, runs frames (pause via Pause_Update / Pause_Open on Start
// or Select) until the transition started by Game_Transition_8005D130 ends,
// then turns the exit reason into the next game mode, e.g. 8 -> results
// (0xC, or 0x19 / 0x14 when Stage_IsTimed), 7 -> level select 9, 9 -> game
// over 0xF.
s32 Game_InGame_8005BF90(void) {
    s32 t;
    u32 pad;
    u16 id;

    Gfx_ResetScreen_8005BF10();
    Game_Transition_8005D130(1, D_800EC410_game.room, 0);
    Gfx_ResetFlip_8005DE10();

    for (;;) {
        Pad_Update_80013254(1);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;

        if ((D_800EC410_game.transitionReq.h & 0xFF) == 6) {
            Game_UpdateExit_8005D8C0();
        } else {
            switch (Pause_Update_80082268()) {
            case 1:
            case 0:
                break;
            case 3:
                Game_Transition_8005D130(7, D_800EC410_game.room, D_800EC410_game.entrance);
                break;
            case 2:
                Game_Transition_8005D130(0x1C, D_800EC410_game.room, D_800EC410_game.entrance);
                break;
            }

            Gfx_SwapBuffers_8005DF78();
            DebugMenu_Run_8007D590();
            MessageWindow_Update_8008E02C();
            Cutscene_UpdateInGame_8009B8DC();
            D_800EC410_game.frame++;
            DebugText_Reset_8008C470();

            if (Transition_Update_80079B70() < 0) {
                break;
            }

            if (D_800A8B38_demoPlaying != 0 && (D_800EC410_game.frame & 0x10)) {
                Font_DrawString_8008231C(D_800AFC40_strDemo, 0x12C, 0xD2, 2);
            }

            Camera_Update_80047BF0();
            Light_SetMode_80015D78(1, 0, 0, 0);

            if (D_800EC410_game.freezeFlags & 1) {
                Player_Draw_80063688();
            } else {
                Player_Update_800607E0();
            }

            if (D_800F51E0_gadgets.vehicleFlags & 0xC) {
                if (D_800F51E0_gadgets.vehicleFlags & 8) {
                    if (D_800EC410_game.playerMode != 3) {
                        D_800B4E8C_boatIdleCb(0);
                        Vehicle_UpdateRemount_8009B7A8();
                    }
                } else {
                    if (D_800EC410_game.playerMode != 1) {
                        D_800B4E90_tankIdleCb(0);
                        Vehicle_UpdateRemount_8009B7A8();
                    }
                }
            }

            if (D_800F5B50_rcCarActive != 0) {
                if (!(D_800EC410_game.freezeFlags & 1)) {
                    RCCar_Update_80099588();
                }

                RCCar_Draw_80099BC0();
            }

            Projectiles_UpdateAll_80084B70();
            Zako_Update_80050C54();
            Monkeys_Update_80042E38();
            Boss_Update_8005AD08();
            RoomGrid_Draw_80043AAC();
            Items_UpdateAndDraw_80084668();
            MessageObj_DrawAll_80071A58();
            RoomModels_Draw_80016F54();
            Effects_Update_80069C4C();
            Effects_UpdatePools_8006AA58();
            Countdown_Draw_800984C8();
            RoomObjs_Update_80088B98();
            Mechanisms_UpdateRoom_8005B6AC();
            Player_UpdateEyes_80067B50();

            if (D_800EC410_game.playerMode != 8 && D_800EC410_game.playerMode != 0xD && !(D_800EC410_game.freezeFlags & 1)) {
                Collision_Update_800724DC();
            }

            Sound_UpdateLoops_80086944();
            Game_UpdateExit_8005D8C0();
            Hud_Draw_8005E120();
            Vram_AnimateTextures_80069258();
            t = VSync(1) - D_800EC410_game.unk82B8;
            D_800B9870_frameTime = t; // frameTime is never read

            if (t <= 0) {
                D_800B9870_frameTime = t + 0xFFFF;
            }
        }

        if (Game_PlayerInControl_8005DCA8() != 0 && EventCam_IsPlaying_8004D124() == 0 && D_800EC410_game.inputLock != 0xB && (D_800EC2F0_playerContact >> 28) != 8) {
            pad = D_800E53E0_pad.changed & D_800E53E0_pad.held;
            if (pad & 0x800) {
                Pause_StopSounds_8007298C();
                Pause_Open_8007F5CC(1);
                Sound_PlaySE_800878D0(2);
            } else if ((pad & 0x100) && D_800EC410_game.stage != 7 && D_800EC410_game.stage != 0xE) {
                Pause_StopSounds_8007298C();
                Pause_Open_8007F5CC(0xA);
                Sound_PlaySE_800878D0(2);
            }
        }

        if ((D_800EC410_game.transitionReq.h & 0xFF) == 6) {
            DrawSync(0);
            VSync(2);

            if (D_800EC410_game.showCurBufOnce != 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.showCurBufOnce = 0;
            } else {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.savedBufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.savedBufIdx ^ 1].draw);
            }

            DrawOTag(D_800EC410_game.ot + 0xFFF);
        } else {
            if (Pause_GetState_8007F634() != 0) {
                *D_800EC410_game.ot |= 0xFFFFFF;
            }

            Gfx_QueueFlip_8005DF10(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw, &D_800EC410_game.db[D_800EC410_game.bufIdx].disp, D_800EC410_game.ot + 0xFFF, 0);
        }
    }

    Gfx_WaitFlip_8005DEBC();

    if (D_800EC410_game.stageKind != 3) {
        Sound_StopAndUnload_800870A8(1);
    }

    id = D_800EC410_game.room;
    if (id == 0x13 || id == 0x24 || (u32)(id - 0x5C) < 7) {
        Gadget_RestoreLoadout_8007CA70();
    }

    switch (D_800EC410_game.transitionReq.h) {
    case 8:
        if (D_800EC410_game.stageKind == 3) {
            Save_SetRaceResult_800964BC(D_800EC410_game.room, 8);
            Sound_StartBGM_80087534();
        }

        Save_UpdateBestTime_800962B0();
        Save_Commit_80095C1C();

        if (Stage_IsTimed_80097758() != 0) {
            if (D_800EC410_game.gameMode == 0x13) {
                if (D_800EC410_game.stageKind != 3) {
                    D_800EC410_game.gameMode = 0x14;
                } else {
                    D_800EC410_game.gameMode = 0x19;
                }
            } else {
                D_800EC410_game.gameMode = 0x19;
            }
        } else {
            D_800EC410_game.gameMode = 0xC;
        }
        break;
    case 29:
        Save_Commit_80095C1C();
        D_800EC410_game.gameMode = 0x1E;
        break;
    case 9:
        D_800EC410_game.lives = 5;
        Save_Commit_80095C1C();
        D_800EC410_game.gameMode = 0xF;
        break;
    case 21:
        Save_StoreFlags_80095DCC();
        Minigame_Run_80011A2C(D_800EC410_game.arcadeGame);
        D_800EC410_game.gameMode = 0xD;
        break;
    case 30:
        Save_StoreFlags_80095DCC();
        D_800EC410_game.gameMode = 0x21;
        break;
    case 23:
        Save_StoreFlags_80095DCC();
        Save_PackHeader_80095E24();
        D_800EC410_game.gameMode = 0x15;
        break;
    case 22:
        Training_Complete_80097900();
        Save_Commit_80095C1C();
        Training_ExitRoom_800979DC();
        break;
    case 26:
        Save_SetRaceResult_800964BC(D_800EC410_game.room, 0x1A);
        Save_Commit_80095C1C();
        Sound_StartBGM_80087534();
        D_800EC410_game.gameMode = 0x19;
        break;
    case 7:
        if (D_800EC410_game.gameMode == 0xB) {
            Save_Commit_80095C1C();
        } else if (D_800EC410_game.gameMode == 0x13) {
            Save_PackHeader_80095E24();
        } else if (D_800EC410_game.gameMode == 0x18) {
            Save_SetRaceResult_800964BC(D_800EC410_game.room, 7);
            Save_Commit_80095C1C();
            D_800EC410_game.gameMode = 0xD;
            break;
        } else if (D_800EC410_game.gameMode == 0xD) {
            if ((u32)(D_800EC410_game.room - 0x5C) < 7) {
                D_800EC410_game.gameMode = 0xD;
                break;
            }

            Save_StoreFlags_80095DCC();
        }

        D_800EC410_game.gameMode = 9;
        break;
    case 27:
        if (D_800EC410_game.gameMode == 0xB) {
            Save_Commit_80095C1C();
        } else if (D_800EC410_game.gameMode == 0x13) {
            Save_PackHeader_80095E24();
        }

        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 3;
        break;
    case 31:
        Save_StoreFlags_80095DCC();
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 8;
        break;
    case 28:
        Save_PackHeader_80095E24();

        if ((u16)(D_800EC410_game.stage - 0x18) < 6) {
            D_800EC410_game.stage = 0x18;
        }

        id = Stage_FirstRoom_8009772C(D_800EC410_game.stage);
        D_800EC410_game.room = id;

        if (id == 0x13 || id == 0x24) {
            Sound_StopAndUnload_800870A8(1);
            VSync(0);
            Cd_ReadFile_800112E4(0x1B, 0x80146000);
            Cd_Sync_8001256C(0);
            Sound_LoadBank_80086D84(2);
        }

        Load_StartTable_80011104(1, D_800EC410_game.room);

        while (Load_Poll_800116C0() == 0) {
            Cd_Manage_800125B8();
            VSync(2);
        }
        break;
    case 32:
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 2;
        break;
    case 34:
        D_800EC410_game.gameMode = 3;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 33:
    default:
        Save_Commit_80095C1C();
        D_800EC410_game.gameMode = 0xD;
        break;
    }

    DrawSync(0);
    VSync(0);
    return 0;
}
