#include "ctx.h"

typedef struct Unk80144570 {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[9];
} Unk80144570;

extern Unk80144570 D_80144570_groundWaves[2];

void TVTower_Boss_ClearGroundWaves_8013ECF4(void) {
    s32 i;
    Unk80144570 *p;

    i = 1;
    p = D_80144570_groundWaves;
    while (i >= 0) {
        p->unkA = 0;
        i--;
        p++;
    }
}
