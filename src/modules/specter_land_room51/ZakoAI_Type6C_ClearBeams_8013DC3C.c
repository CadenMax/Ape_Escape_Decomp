#include "ctx.h"

typedef struct Unk8013FB90 {
    u8 unk00[0x18];
    u8 state;                           // beam state, 0 = free
    u8 unk19[0x17];
} Unk8013FB90;

extern Unk8013FB90 D_8013FB90_beams[4];

void ZakoAI_Type6C_ClearBeams_8013DC3C(void) {
    s32 i;
    Unk8013FB90 *p;

    i = 3;
    p = D_8013FB90_beams;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
