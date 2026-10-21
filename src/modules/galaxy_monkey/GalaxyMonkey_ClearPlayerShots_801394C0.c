#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyShot *D_8013FD20_playerShots;

void GalaxyMonkey_ClearPlayerShots_801394C0(void) {
    GalaxyShot *p;
    s32 i;

    p = D_8013FD20_playerShots;

    for (i = 0x17; i >= 0; i--) {
        p->active = 0;
        p++;
    }
}
