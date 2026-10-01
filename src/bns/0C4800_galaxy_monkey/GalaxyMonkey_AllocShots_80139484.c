#include "ctx.h"
#include "galaxymonkey.h"

extern void *Mem_Smalloc_8008C17C(int size);
// [0] is D_8013FD20_playerShots, [1] is D_8013FD24_enemyShots: the pair is
// addressed from one base here.
extern GalaxyShot *D_8013FD20_playerShots[2];

void GalaxyMonkey_AllocShots_80139484(void) {
    D_8013FD20_playerShots[0] = Mem_Smalloc_8008C17C(0x120);
    D_8013FD20_playerShots[1] = Mem_Smalloc_8008C17C(0x180);
}
