#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"
s32 PadInfoMode_80111F00(s32 port, s32 a, s32 b) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);

    switch (a) {
    case InfoModeCurID:
        return p->curId;
    case InfoModeCurExID:
        return p->curExId;
    case InfoModeCurExOffs:
        return p->curExOffs;
    case InfoModeIdTable:
        if (b < 0) {
            return p->idCount;
        }

        return (b < p->idCount) ? p->idTable[b] : 0;
    case 100:
        return p->failTotal;
    }

    return 0;
}
