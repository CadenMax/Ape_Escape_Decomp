#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayers D_8013FC38_players;
extern GalaxyPlayState D_8013F420_playState;
extern u8 D_8013EEFC_strPlayer1[];
extern u8 D_8013EF08_strPlayer2[];
extern u8 D_8013EF14_strHighScore[];

extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void GalaxyMonkey_DrawSmallText_8013850C(s32, s32, u8 *, s32);
extern void GalaxyMonkey_DrawLifeIcon_8013B484(s32, s32);

void GalaxyMonkey_DrawHud_8013B18C(void) {
    u8 *buf = (u8 *)0x1F800000;
    u32 t, q;
    s32 st, sq;
    s32 i;
    s32 d;

    if (D_8013FC38_players.pl[0].score > 99999999) {
        D_8013FC38_players.pl[0].score = 99999999;
    }

    if (D_8013FC38_players.pl[1].score > 99999999) {
        D_8013FC38_players.pl[1].score = 99999999;
    }

    GalaxyMonkey_SetTextPalette_80138390(0);
    t = D_8013FC38_players.pl[0].score;
    buf[8] = 0;

    if (D_8013F420_playState.hiScore < t) {
        D_8013F420_playState.hiScore = t;
    }

    for (i = 7; i >= 0; i--) {
        d = t % 10;
        buf[i] = d + '0';
        t /= 10;
    }

    GalaxyMonkey_DrawText_801383A8(0x10, 0x1A, buf, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(1);
    GalaxyMonkey_DrawSmallText_8013850C(0x22, 0x12, D_8013EEFC_strPlayer1, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(1);
    t = D_8013FC38_players.pl[1].score;
    buf[8] = 0;

    if (D_8013F420_playState.hiScore < t) {
        D_8013F420_playState.hiScore = t;
    }

    for (i = 7; i >= 0; i--) {
        d = t % 10;
        buf[i] = d + '0';
        t /= 10;
    }

    GalaxyMonkey_DrawText_801383A8(0x106, 0x1A, buf, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(0);
    GalaxyMonkey_DrawSmallText_8013850C(0x118, 0x12, D_8013EF08_strPlayer2, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(2);
    st = D_8013F420_playState.hiScore;

    for (i = 7; i >= 0; i--) {
        d = st % 10;
        buf[i] = d + '0';
        st /= 10;
    }

    GalaxyMonkey_DrawText_801383A8(0x90, 0x1A, buf, 0x808080);
    GalaxyMonkey_DrawSmallText_8013850C(0x98, 0x12, D_8013EF14_strHighScore, 0x808080);

    if (D_8013FC38_players.pl[0].state) {
        for (i = 0; i < D_8013FC38_players.pl[0].lives; i++) {
            GalaxyMonkey_DrawLifeIcon_8013B484(0x10 + i * 0x18, 0x24);
        }
    }

    if (D_8013FC38_players.pl[1].state) {
        for (i = 0; i < D_8013FC38_players.pl[1].lives; i++) {
            GalaxyMonkey_DrawLifeIcon_8013B484(0x150 - i * 0x18, 0x24);
        }
    }
}
