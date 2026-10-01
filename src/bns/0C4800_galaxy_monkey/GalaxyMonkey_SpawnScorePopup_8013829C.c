#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPopup D_8013FCD8_scorePopups[];

void GalaxyMonkey_SpawnScorePopup_8013829C(s16 x, s16 y, s32 text, s32 player) {
    GalaxyPopup *popup;
    s32 i;

    for (popup = D_8013FCD8_scorePopups, i = 0; i < 6; popup++, i++) {
        if (popup->timer <= 0) {
            popup->text = (u8 *)text;
            popup->x = x;
            popup->y = y;
            popup->timer = 0x3C;
            popup->clut = (s16) (((0xF1 - player) << 6) | 0x37);
            return;
        }
    }
}
