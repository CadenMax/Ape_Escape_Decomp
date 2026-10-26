#include "ctx.h"
#include "banana.h"

void Banana_PadSetConnected_8010180C(BananaPad *pad, s32 port, s8 value) {
    pad->connected[port] = value;
}
