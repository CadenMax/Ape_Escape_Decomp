#include "ctx.h"
#include "mini3_libpad.h"
// combination entries (PadInfoComb with a < 0)
extern PadPort *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoAct_80111FF8(s32 port, s32 a, s32 b) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);
    PadActInfo *m;

    if (a < 0) {
        return p->actCount;
    }

    if (a < p->actCount) {
        m = &p->actInfo[a];

        switch (b) {
        case 1: return m->func;
        case 2: return m->sub;
        case 3: return m->size;
        case 4: return m->curr;
        case 5: return m->sign;
        }
    }

    return 0;
}
