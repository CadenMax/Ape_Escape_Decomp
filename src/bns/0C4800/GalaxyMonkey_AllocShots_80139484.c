#include "ctx.h"

extern void *Mem_Smalloc_8008C17C(int size);
extern void *D_8013FD20_playerShots[2];

void GalaxyMonkey_AllocShots_80139484(void) {
    D_8013FD20_playerShots[0] = Mem_Smalloc_8008C17C(0x120);
    D_8013FD20_playerShots[1] = Mem_Smalloc_8008C17C(0x180);
}
