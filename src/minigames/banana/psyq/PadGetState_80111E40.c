#include "ctx.h"
#include "mini3_libpad.h"

extern PadPort *(*D_80118C14_padFuncPort2Info)(s32);

s32 PadGetState_80111E40(s32 port) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);

    if ((*(u32 *)&p->actLen & 0xFFFF0000) || (p != p->unk10 && p->unk38 != 0) || *p->recvBuf != 0) {
        switch (p->state) {
        case 2:
            return 1;
        case 3:
            return 1;
        case 6:
            return 4;
        }
    }

    return p->state;
}
