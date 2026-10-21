#include "ctx.h"

typedef struct Unk80144590 {
    u8 pad0[0xB];
    u8 life;                            // frames left, 0 = free slot
} Unk80144590;

extern Unk80144590 D_80144590_debris[16];

s32 Mechanism_DebrisInit_8013D000(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_80144590_debris[i].life = 0;
    }

    return 0;
}
