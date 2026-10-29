#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"
s32 PadInfoAct_80111FF8(s32 port, s32 a, s32 b) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);
    PadActInfo *m;

    if (a < 0) {
        return p->actCount;
    }

    if (a < p->actCount) {
        m = &p->actInfo[a];

        switch (b) {
        case InfoActFunc: return m->func;
        case InfoActSub: return m->sub;
        case InfoActSize: return m->size;
        case InfoActCurr: return m->curr;
        case InfoActSign: return m->sign;
        }
    }

    return 0;
}
