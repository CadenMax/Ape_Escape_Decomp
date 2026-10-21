#include "ctx.h"
typedef struct {
    u16 *idTable; u8 pad4[0x4C - 0x4]; s32 failTotal; // failed exchanges ever (PadInfoMode 100)
    u8 pad50[0xE3 - 0x50]; u8 idCount; u8 curExOffs; u8 padE5; u16 curExId; u8 curId; // current terminal ID (InfoModeCurID)
} Port;
extern Port *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoMode_80111F00(s32 port, s32 a, s32 b) {
    Port *p = D_80118C14_padFuncPort2Info(port);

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
