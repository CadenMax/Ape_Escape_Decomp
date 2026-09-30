#include "ctx.h"

typedef struct Unk801452E0 {
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x17];
} Unk801452E0;

extern Unk801452E0 D_801452E0_beams[];

void SpecterLand_Boss2_ClearBeams_8013E7F8(void) {
    Unk801452E0 *p;
    s32 i;

    i = 3;
    p = D_801452E0_beams;
    do {
        p->unk14 = 0;
        p++;
    } while (--i >= 0);
}
