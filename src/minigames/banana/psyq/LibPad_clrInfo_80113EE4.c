#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_160: direct-port helper.
void LibPad_clrInfo_80113EE4(PadPort *p) {
    s32 i;
    u8 *q;

    if (p->state != PadStateDiscon) {
        p->state = PadStateDiscon;
        p->step = 0;
        p->curExId = 0;
        p->sendFunc = 0;
        p->recvFunc = 0;
        p->idCount = 0;
        p->curExOffs = 0;
        p->curExId = 0;
        p->actCount = 0;
        p->combCount = 0;
        p->idTable = 0;
        p->actInfo = 0;
        p->combInfo = 0;
        q = p->actAlign;

        for (i = 0; i < 6; i++) {
            *q++ = 0xFF;
        }
    }
}
