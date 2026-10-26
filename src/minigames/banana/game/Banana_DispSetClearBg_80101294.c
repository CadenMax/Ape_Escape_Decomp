#include "ctx.h"
#include "banana.h"

void Banana_DispSetClearBg_80101294(BananaDisp *o, u8 f) {
    u8 v = (f != 0);

    o->clearBg = v;
    o->drawEnv[0].isbg = v;
    o->drawEnv[1].isbg = o->clearBg;
}
