#include "ctx.h"
#include "mini3_libpad.h"
extern PadPort *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoMode_80111F00(s32 port, s32 a, s32 b) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);

    switch (a) {
    case 1:
        return p->curId;
    case 2:
        return p->curExId;
    case 3:
        return p->curExOffs;
    case 4:
        if (b < 0) {
            return p->idCount;
        }

        return (b < p->idCount) ? p->idTable[b] : 0;
    case 100:
        return p->failTotal;
    }

    return 0;
}
