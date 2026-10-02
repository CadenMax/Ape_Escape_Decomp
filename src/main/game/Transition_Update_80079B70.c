#include "ctx.h"
#include "cd.h"
#include "game.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern Game D_800EC410_game;
extern Vec8 D_800A5FB0_transitionUpdateClearRect;
extern CdManager D_800E3950_cd;
extern void Transition_DrawFade_80079ED8(void);
extern s32 Stage_IsTimed_80097758(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Hud_ShowLivesPanel_800956E0(s32, s32);
extern void Hud_ShowMonkeyPanel_80095324(s32);
extern void Hud_ShowCookies_8005E45C(s32);
extern s32 Transition_DrawWipe_80079F2C(void);
extern void func_80028870(Vec8 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void Load_ReadCurrent_80011208(void);
extern s32 Load_Poll_800116C0(void);

s32 Transition_Update_80079B70(void) {
    Vec8 v;
    u8 m;

    v = D_800A5FB0_transitionUpdateClearRect;
    switch (D_800EC410_game.transitionKind) {
    case 0:
        break;
    case 1:
        m = D_800EC410_game.transitionReq.b;
        if (m != 1 && m != 13 && m != 2) {
            D_800EC410_game.transitionKind = 0;
            break;
        }
        Transition_DrawFade_80079ED8();
        if (--D_800EC410_game.transitionTimer > 0) {
            return 0;
        }
        D_800EC410_game.transitionTimer = 0;
        D_800EC410_game.transitionKind = 0;
        switch (D_800EC410_game.transitionReq.b) {
        case 1:
            if (Stage_IsTimed_80097758() == 0 && D_800EC410_game.level != 33) {
                Game_Transition_8005D130(0x18, D_800EC410_game.room, D_800EC410_game.entrance);
            } else {
                Game_Transition_8005D130(0x19, D_800EC410_game.room, D_800EC410_game.entrance);
            }
            break;
        case 13:
            Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
            Hud_ShowLivesPanel_800956E0(0, 0);
            Hud_ShowMonkeyPanel_80095324(0);
            Hud_ShowCookies_8005E45C(0);
            return 0;
        default:
            Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }
        break;
    case 4:
        Transition_DrawWipe_80079F2C();
        if (--D_800EC410_game.transitionTimer > 0) {
            return 0;
        }
        D_800EC410_game.transitionTimer = 0;
        D_800EC410_game.transitionKind = 0;
        Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
        break;
    case 2:
        Transition_DrawFade_80079ED8();
        if (++D_800EC410_game.transitionTimer < 48) {
            return 0;
        }
        D_800EC410_game.transitionKind = 0;
        D_800EC410_game.transitionTimer = 0;
        func_80028870(&v, 0, 0, 0);
        func_800286EC(0);
        return -1;
    case 3:
        Transition_DrawFade_80079ED8();
        if (++D_800EC410_game.transitionTimer < 48) {
            return 0;
        }
        D_800EC410_game.transitionKind = 0;
        D_800EC410_game.transitionTimer = 0;
        Sound_StopAndUnload_800870A8(2);
        func_80028870(&v, 0, 0, 0);
        func_800286EC(0);
        while (D_800E3950_cd.state != 0) {
            D_800EC410_game.frame++;
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        Load_ReadCurrent_80011208();
        while (Load_Poll_800116C0() >= 0) {
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        Game_Transition_8005D130(0xD, D_800EC410_game.room, D_800EC410_game.entrance);
        break;
    }
    return 0;
}
