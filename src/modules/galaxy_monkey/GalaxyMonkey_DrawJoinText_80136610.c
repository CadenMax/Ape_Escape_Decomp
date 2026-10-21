#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern GalaxyPlayers D_8013FC38_players;
extern Game D_800EC410_game;

extern char T_8013EAD0[];
extern char D_8013EAD4_strPress[];
extern char D_8013EADC_strStartButton[];
extern char D_8013EAEC_str2P[];
extern char D_8013EAF0_strPressStartButton[];

extern void GalaxyMonkey_SetTextPalette_80138390(int);
extern void GalaxyMonkey_DrawText_801383A8(int x, int y, const char *s, int color);
extern void GalaxyMonkey_DrawSmallText_8013850C(int, int, char *, int);

void GalaxyMonkey_DrawJoinText_80136610(void) {
    GalaxyMonkey_SetTextPalette_80138390(0);
    GalaxyMonkey_DrawText_801383A8(0x60, 0x3C, T_8013EAD0, 0x808080);

    if (D_8013FC38_players.pl[0].state == 0) {
        GalaxyMonkey_DrawText_801383A8(0x50, 0x7E, D_8013EAD4_strPress, 0x808080);
        GalaxyMonkey_DrawText_801383A8(0x26, 0x8A, D_8013EADC_strStartButton, 0x808080);
    }

    GalaxyMonkey_SetTextPalette_80138390(1);
    GalaxyMonkey_DrawText_801383A8(0x108, 0x3C, D_8013EAEC_str2P, 0x808080);

    if (D_8013FC38_players.pl[1].state == 0) {
        GalaxyMonkey_DrawText_801383A8(0xFC, 0x7E, D_8013EAD4_strPress, 0x808080);
        GalaxyMonkey_DrawText_801383A8(0xD2, 0x8A, D_8013EADC_strStartButton, 0x808080);
    }

    if (D_800EC410_game.frame & 0x20) {
        GalaxyMonkey_SetTextPalette_80138390(2);
        GalaxyMonkey_DrawSmallText_8013850C(0x78, 0xC8, D_8013EAF0_strPressStartButton, 0x808080);
    }
}
