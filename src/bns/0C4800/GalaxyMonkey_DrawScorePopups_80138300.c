#include "ctx.h"
#include "galaxymonkey.h"
extern GalaxyText D_8013FCC0;
extern void GalaxyMonkey_DrawSmallText_8013850C(s32, s32, s32, s32);
void GalaxyMonkey_DrawScorePopups_80138300(void) {
    s32 i;
    GalaxyPopup *p = D_8013FCC0.popups;
    for (i = 0; i < 6; i++, p++) {
        if (p->timer != 0) {
            p->timer--;
            D_8013FCC0.clut = p->clut;
            GalaxyMonkey_DrawSmallText_8013850C(p->x, p->y, (s32)p->text, 0x808080);
        }
    }
}
