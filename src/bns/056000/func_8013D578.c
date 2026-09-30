#include "ctx.h"
#include "zako.h"

extern s32 func_8013D520(Zako *);

void func_8013D578(Zako *arg0) {
    if (func_8013D520(arg0) != 0) {
        arg0->state = 0xB;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
    }
}
