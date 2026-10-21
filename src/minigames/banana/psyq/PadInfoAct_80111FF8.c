#include "ctx.h"
typedef struct { u8 b[5]; } Mode;
typedef struct { u8 pad[4]; Mode *actInfo; void *combInfo; u8 padC[0xE9 - 0xC]; u8 actCount; u8 combCount; } Port; // combination entries (PadInfoComb with a < 0)
extern Port *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoAct_80111FF8(s32 port, s32 a, s32 b) {
    Port *p = D_80118C14_padFuncPort2Info(port);
    Mode *m;

    if (a < 0) {
        return p->actCount;
    }

    if (a < p->actCount) {
        m = &p->actInfo[a];

        switch (b) {
        case 1: return m->b[0];
        case 2: return m->b[1];
        case 3: return m->b[2];
        case 4: return m->b[3];
        case 5: return m->b[4];
        }
    }

    return 0;
}
