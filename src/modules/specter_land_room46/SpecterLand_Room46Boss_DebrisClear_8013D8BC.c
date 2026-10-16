#include "ctx.h"
#include "room46boss.h"

extern Room46BossDebris D_80142368_debris[];

void SpecterLand_Room46Boss_DebrisClear_8013D8BC(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80142368_debris[i].life = 0;
    }
}
