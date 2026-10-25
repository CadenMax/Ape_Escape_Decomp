#include "ctx.h"
#include "zako.h"

// Zako_ClampAnimFrame_800570F4 - verified byte-identical
void Zako_ClampAnimFrame_800570F4(Zako *z, s32 n) {
    if (z->animFrame >= n) {
        z->animFrame = n - 1;
    }
}
