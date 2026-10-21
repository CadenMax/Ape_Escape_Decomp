#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x10];
    struct Pad *unk10;
    u8 pad14[0x30 - 0x14];
    u8 *recvBuf;                        // caller receive buffer (PadInitDirect argument)
    u32 unk34;
    u8 unk38;
    u8 pad39[0x49 - 0x39];
    u8 state;                           // port state; PadGetState returns it, but reports 2 and 3 as 1 and 6 as 4 in some cases
} Pad;

extern Pad *(*D_80118C14_padFuncPort2Info)(s32);

s32 PadGetState_80111E40(s32 port) {
    Pad *p = D_80118C14_padFuncPort2Info(port);

    if ((p->unk34 & 0xFFFF0000) || (p != p->unk10 && p->unk38 != 0) || *p->recvBuf != 0) {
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
