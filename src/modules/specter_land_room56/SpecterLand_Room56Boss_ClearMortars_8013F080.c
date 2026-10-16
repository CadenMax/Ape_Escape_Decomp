#include "ctx.h"
#include "room56boss.h"

extern Room56BossMortar D_80145390_mortars[8];

void SpecterLand_Room56Boss_ClearMortars_8013F080(void) {
    s32 i;
    Room56BossMortar *ptr;

    i = 7;
    ptr = D_80145390_mortars;
    do {
        ptr->state = 0;
        i--;
        ptr++;
    } while (i >= 0);
}
