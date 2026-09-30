#include "ctx.h"

typedef struct Unk80140AB8 {
    u8 unk_00[0x1C];
    u8 unk_1C;
    u8 unk_1D[7];
} Unk80140AB8;

extern Unk80140AB8 D_80140AB8_zaps[16];
extern u8 D_80140CF8_nextZap;

void SpecterLand_Boss1_ClearZaps_8013E4D8(void) {
    s32 i;
    Unk80140AB8 *p;

    i = 15;
    p = D_80140AB8_zaps;
    for (; i >= 0; i--) {
        p->unk_1C = 0;
        p++;
    }
    D_80140CF8_nextZap = 0;
}
