#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyGameOver D_8013FD98_gameOverState;
extern GalaxyPlayState D_8013F420_playState;
extern GalaxyPlayers D_8013FC38_players;
extern s16 D_8013F442_playMode;
extern char D_8013EFFC_strGameOver[];

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void GalaxyMonkey_ExplodeAllEnemies_80136000(void);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32 x, s32 y, const char *s, s32 color);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_ResetBonusTally_8013DFB4(void);
extern s32 GalaxyMonkey_BonusTally_8013DFC0(void);

s32 GalaxyMonkey_GameOver_8013E754(void) {
    s32 timer;
    s32 y;

    timer = D_8013FD98_gameOverState.timer;

    if (D_8013F420_playState.clock > 0) {
        D_8013F420_playState.clock = 0;
    }

    if (timer == 0) {
        D_8013FD98_gameOverState.loopHandle = Sound_PlayLooped_800879B8(0, 0x50);
        GalaxyMonkey_ExplodeAllEnemies_80136000();
    }

    timer++;
    if (timer < 0x1AC) {
        GalaxyMonkey_SetTextPalette_80138390(3);
        y = timer - 6;
        if (y >= 0x7B) {
            y = 0x7A;
        }

        GalaxyMonkey_DrawText_801383A8(0x8A, y, D_8013EFFC_strGameOver, 0x808080);

        if (timer == 0x7F) {
            if (D_8013FD98_gameOverState.loopHandle != -1) {
                Sound_StopSE_80088144(0x50, D_8013FD98_gameOverState.loopHandle);
            }

            Sound_PlaySE_800878D0(0x6C);
        }
    }

    if (D_8013F442_playMode == 3) {
        if (timer < 0x1E8) {
            GalaxyMonkey_ResetBonusTally_8013DFB4();
        } else {
            if (GalaxyMonkey_BonusTally_8013DFC0() != 0) {
                return 1;
            }

            timer--;
        }
    } else if (timer >= 0x9F) {
        if (timer >= 0x1AD) {
            return 1;
        }

        if ((D_8013FC38_players.held1 & D_8013FC38_players.changed1 & 0x860) != 0) {
            return 1;
        }
    }

    D_8013FD98_gameOverState.timer = timer;
    return 0;
}
