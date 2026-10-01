#include "ctx.h"
#include "finalget.h"

extern FinalGetDebris D_801429C0_floorDebris[];

void FinalGet_FloorDebrisClear_801407BC(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_801429C0_floorDebris[i].life = 0;
    }
}
