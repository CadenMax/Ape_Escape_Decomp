#include "ctx.h"
typedef struct {
    u16 *unk0; u8 pad4[0x4C - 0x4]; s32 unk4C;
    u8 pad50[0xE3 - 0x50]; u8 unkE3; u8 unkE4; u8 padE5; u16 unkE6; u8 unkE8;
} Port;
extern Port *(*D_80118C14_padFuncPort2Info)();
s32 PadInfoMode_80111F00(s32 port, s32 a, s32 b) {
    Port *p = D_80118C14_padFuncPort2Info(port);
    switch (a) {
    case 1:
        return p->unkE8;
    case 2:
        return p->unkE6;
    case 3:
        return p->unkE4;
    case 4:
        if (b < 0) {
            return p->unkE3;
        }
        return (b < p->unkE3) ? p->unk0[b] : 0;
    case 100:
        return p->unk4C;
    }
    return 0;
}
