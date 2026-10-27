#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padif.obj, main's LIBPAD_PADIF_1CC slot: one _padSioRW2 exchange, -9 on a bad reply.
s32 LibPad_intFuncAck_8011397C(PadPort *p) {
    s32 r;
    s32 a;

    a = 0;

    if ((*p->rxRaw >> 4) == 8) {
        a = p->cmd == 0;
    }

    r = LibPad_padSioRW2_80112B34(p, (u8)D_80118C08_padFuncGetTxd(p, a));
    if (r == 0x5A || r == 0 || r < 0) {
        return r;
    }

    return -9;
}
