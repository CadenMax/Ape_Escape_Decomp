#include "ctx.h"

typedef struct Unk8013E4A8 {
    u8 unk0[0xC];
    u8 unkC;
    u8 unkD[3];
} Unk8013E4A8;

extern Unk8013E4A8 D_801451D8_zaps[16];
extern u8 D_801452D8_nextZap;

void SpecterLand_Boss2_ClearZaps_8013E4A8(void) {
    Unk8013E4A8 *p;
    s32 i;

    i = 15;
    p = D_801451D8_zaps;
    do {
        p->unkC = 0;
        i--;
        p++;
    } while (i >= 0);
    D_801452D8_nextZap = 0;
}
