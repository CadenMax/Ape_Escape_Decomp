#include "ctx.h"

typedef struct Unk8013FAD0 {
    s8 pad0[0xB];
    s8 life;                            // frames left; 0 = free slot (Mechanism_DebrisUpdate's Debris.life)
} Unk8013FAD0;

extern Unk8013FAD0 D_8013FAD0_debris[16];

// The room 0x51 handler table has six entries. This pair is the sixth; its group word lies past the end of the file, in BSS.
s32 Mechanism_DebrisInit_8013D000(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_8013FAD0_debris[i].life = 0;
    }

    return 0;
}
