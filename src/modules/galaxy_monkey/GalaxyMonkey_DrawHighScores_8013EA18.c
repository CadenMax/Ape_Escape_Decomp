#include "ctx.h"
#include "galaxymonkey.h"

extern void GalaxyMonkey_SetTextPalette_80138390(int);
extern void GalaxyMonkey_DrawText_801383A8(int x, int y, const char *s, int color);
extern void GalaxyMonkey_DrawSegmentNumber_8013E978(int x, int y, int val);
extern const char D_8013F008_strHighScores[];
extern const char D_8013EBA0_strNormalPlay[];
extern const char D_8013EBAC_strTimeAttack[];
extern GalaxyPlayState D_8013F420_playState;

void GalaxyMonkey_DrawHighScores_8013EA18(void) {
    GalaxyMonkey_SetTextPalette_80138390(2);
    GalaxyMonkey_DrawText_801383A8(0x7E, 0x34, D_8013F008_strHighScores, 0x808080);
    GalaxyMonkey_SetTextPalette_80138390(0);
    GalaxyMonkey_DrawText_801383A8(0x7E, 0x4A, D_8013EBA0_strNormalPlay, 0x808080);
    GalaxyMonkey_DrawSegmentNumber_8013E978(0x66, 0x62, D_8013F420_playState.hiNormal);
    GalaxyMonkey_SetTextPalette_80138390(0);
    GalaxyMonkey_DrawText_801383A8(0x48, 0x8C, D_8013EBAC_strTimeAttack, 0x808080);
    GalaxyMonkey_DrawSegmentNumber_8013E978(0x66, 0xA4, D_8013F420_playState.hiTimeAttack);
}
