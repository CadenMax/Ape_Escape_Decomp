#include "ctx.h"
#include "mini3_libpad.h"
// combination entries (PadInfoComb with a < 0)
extern PadPort *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoComb_801120CC(s32 port, s32 a, s32 b) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);
    PadCombEntry *e;

    if (a < 0) {
        return p->combCount;
    }

    if (a < p->combCount) {
        e = &p->combInfo[a];

        if (b < 0) {
            return e->n;
        }

        if (b < e->n) {
            return e->data[b];
        }

        return 0;
    }

    return 0;
}
