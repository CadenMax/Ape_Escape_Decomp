#include "ctx.h"
#include "mini3_libpad.h"
#include "libpad.h"

s32 PadGetState_80111E40(s32 port) {
    PadPort *p = D_80118C14_padFuncPort2Info(port);

    if ((*(u32 *)&p->actLen & 0xFFFF0000) || (p != p->unk10 && p->unk38 != 0) || *p->recvBuf != 0) {
        switch (p->state) {
        case PadStateFindCTP1:
            return PadStateFindPad;
        case PadStateFindCTP2:
            return PadStateFindPad;
        case PadStateStable:
            return PadStateReqInfo;
        }
    }

    return p->state;
}
