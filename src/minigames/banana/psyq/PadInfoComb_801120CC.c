#include "ctx.h"
typedef struct { u8 n; u8 pad[3]; u8 *data; } Act;
typedef struct { u8 pad[4]; u8 *actInfo; Act *combInfo; u8 padC[0xE9 - 0xC]; u8 actCount; u8 combCount; } Port; // combination entries (PadInfoComb with a < 0)
extern Port *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoComb_801120CC(s32 port, s32 a, s32 b) {
    Port *p = D_80118C14_padFuncPort2Info(port);
    Act *e;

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
