#include "ctx.h"
typedef struct {
    s32 unk0;
    s32 unk4;
} Stat;
extern Stat *D_80118C60_intrStat;
extern void (*D_80118C28)(void);
// Psy-Q LIBPAD padmain.obj internal, same code as main's LIBPAD_PADMAIN_144 (0x8002C104): libpad per-port helper.
s32 LibPad_isVsync_80112388(void) {
    Stat *s = D_80118C60_intrStat;
    if (!(s->unk4 & 1)) {
        return 0;
    }
    if (!(s->unk0 & 1)) {
        return 0;
    }
    if (D_80118C28 != 0) {
        D_80118C28();
    }
    return 1;
}
