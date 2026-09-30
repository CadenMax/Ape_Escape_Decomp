#include "ctx.h"
typedef struct { u8 n; u8 pad[3]; u8 *data; } Act;
typedef struct { u8 pad[4]; u8 *unk4; Act *unk8; u8 padC[0xE9 - 0xC]; u8 unkE9; u8 unkEA; } Port;
extern Port *(*D_80118C14)();
s32 PadInfoComb_801120CC(s32 port, s32 a, s32 b) {
    Port *p = D_80118C14(port);
    Act *e;
    if (a < 0) {
        return p->unkEA;
    }
    if (a < p->unkEA) {
        e = &p->unk8[a];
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
