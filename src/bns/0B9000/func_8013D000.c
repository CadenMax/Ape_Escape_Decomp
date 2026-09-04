#include "ctx.h"

typedef struct Unk8013FAD0 {
    s8 pad0[0xB];
    s8 unkB;
} Unk8013FAD0;

extern Unk8013FAD0 D_8013FAD0[16];

s32 func_8013D000(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_8013FAD0[i].unkB = 0;
    }
    return 0;
}
