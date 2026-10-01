#include "ctx.h"
#include "specterboss2.h"

extern Boss2Mortar D_80145390_mortars[8];

void SpecterLand_Boss2_ClearMortars_8013F080(void) {
    s32 i;
    Boss2Mortar *ptr;

    i = 7;
    ptr = D_80145390_mortars;
    do {
        ptr->state = 0;
        i--;
        ptr++;
    } while (i >= 0);
}
