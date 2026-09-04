#include "ctx.h"

typedef struct Unk800E53E0 {
    s8 pad0[0x1BC];
    s16 unk1BC;
    s16 unk1BE;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;

s16 func_8013D000(void) {
    if ((D_800E53E0.unk1BC >= 0x321) || (D_800E53E0.unk1BE >= 0x321)) {
        return 1;
    }
    return 0;
}
