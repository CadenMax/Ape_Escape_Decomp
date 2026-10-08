#include "ctx.h"

typedef struct S_8010180C {
    u8 unk00[0x4C];
    s8 connected;                       // per port, base + port + 0x4C
} S_8010180C;

void Banana_PadSetConnected_8010180C(u8 *base, s32 port, s8 value) {
    S_8010180C *p = (S_8010180C *)(base + port);
    p->connected = value;
}
