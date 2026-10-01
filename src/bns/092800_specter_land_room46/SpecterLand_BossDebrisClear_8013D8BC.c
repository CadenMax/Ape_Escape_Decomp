#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossDebris D_80142368_debris[];

void SpecterLand_BossDebrisClear_8013D8BC(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80142368_debris[i].life = 0;
    }
}
