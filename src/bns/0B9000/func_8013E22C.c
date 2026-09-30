#include "ctx.h"
#include "zako.h"

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013E22C(Zako *ent) {
    if (ent->unk7C == -1) {
        ent->unk7C = func_8008850C(0x7065, 0x1000, &ent->posX);
    }
}
