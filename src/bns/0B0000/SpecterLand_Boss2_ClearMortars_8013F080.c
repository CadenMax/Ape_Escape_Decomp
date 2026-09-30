#include "ctx.h"

typedef struct Unk80145390 {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[0x9];
} Unk80145390;

extern Unk80145390 D_80145390_mortars[8];

void SpecterLand_Boss2_ClearMortars_8013F080(void) {
    s32 i;
    Unk80145390 *ptr;

    i = 7;
    ptr = D_80145390_mortars;
    do {
        ptr->unkA = 0;
        i--;
        ptr++;
    } while (i >= 0);
}
