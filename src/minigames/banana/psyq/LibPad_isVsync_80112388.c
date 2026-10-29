// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80118C60_intrStat
#include "ctx.h"
#include "mini3_libpad.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern void (*D_80118C28_padFuncIntGun)(void);

typedef struct {
    s32 stat;                           // I_STAT (0x1F801070)
    s32 mask;                           // I_MASK (0x1F801074)
} Stat;

// Declared as `Stat *D_80118C60_intrStat` (mini3_libpad.h declares `volatile s32 *D_80118C60_intrStat`): the shipped
// code in this file needs it.
extern Stat *D_80118C60_intrStat;

// Psy-Q LIBPAD padmain.obj internal, same code as main's LIBPAD_PADMAIN_144 (0x8002C104): checks the VBLANK interrupt (bit 0 of I_MASK and I_STAT); when set, calls D_80118C28_padFuncIntGun if non-null and returns 1.
s32 LibPad_isVsync_80112388(void) {
    Stat *s = D_80118C60_intrStat;
    if (!(s->mask & 1)) {
        return 0;
    }

    if (!(s->stat & 1)) {
        return 0;
    }

    if (D_80118C28_padFuncIntGun != 0) {
        D_80118C28_padFuncIntGun();
    }

    return 1;
}
