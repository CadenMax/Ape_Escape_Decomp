#include "ctx.h"
#include "player.h"
#include "game.h"

extern s16 D_800B38A4_stageStartState;
extern u16 D_800B38A6_stageStartTimer;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void Player_SetMode_8007B3D4(s32 arg0);
extern void Sound_PlaySE_800878D0(s32);
extern void Hud_ShowCookies_8005E45C(s32);
extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Countdown_SetDigit_80098410(s32);
extern void StageClock_Start_8005DD48(void);
extern s32 Room_EntryShowsHud_80097700(void);
extern void Hud_ShowLivesPanel_800956E0(s32, s32);
extern void Hud_ShowMonkeyPanel_80095324(s32);

s32 Transition_StageStartUpdate_80095110(void) {
    s32 temp_s0;
    u16 temp_v0;
    s16 val;

    switch (D_800B38A4_stageStartState) {
    case 0:
        temp_v0 = D_800EC2A0_player.flyTimer - 1;
        D_800EC2A0_player.flyTimer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            D_800B38A4_stageStartState = 3;
        }
        break;
    case 2:
        temp_s0 = D_800EC2A0_player.flyTimer;
        if (temp_s0 > 0) {
            temp_s0--;
            if (temp_s0 == 0) {
                Player_SetMode_8007B3D4(0);
                Player_SetMode_8007B3D4(0xB);
            }
            D_800EC2A0_player.flyTimer = temp_s0;
        }
        /* fallthrough */
    case 1:
        val = (s16) D_800B38A6_stageStartTimer;
        if (val == 0) {
            Sound_PlaySE_800878D0(7);
            Countdown_SetDigit_80098410(1);
            D_800EC410_game.freezeFlags = 0;
            D_800B38A4_stageStartState = 3;
        } else if ((s16) (val % 30) == 0) {
            Sound_PlaySE_800878D0(6);
            Countdown_SetDigit_80098410((s16) ((s16) D_800B38A6_stageStartTimer / 30) + 1);
        }
        D_800B38A6_stageStartTimer = D_800B38A6_stageStartTimer - 1;
        break;
    case 3:
        StageClock_Start_8005DD48();
        Game_Transition_8005D130((D_800EC410_game.exitReason.h & 0x6000) | 3, D_800EC410_game.room, D_800EC410_game.entrance);
        Player_SetMode_8007B3D4(0);
        if (Room_EntryShowsHud_80097700() != 0) {
            Hud_ShowLivesPanel_800956E0(0, 0);
            Hud_ShowMonkeyPanel_80095324(0);
            Hud_ShowCookies_8005E45C(0);
        }
        D_800B38A4_stageStartState = 4;
        break;
    }
    return 0;
}
