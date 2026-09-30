#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

Zako *ZakoAI_Type67_FindTwin_8013D130(Zako *arg0, s32 arg1, s32 arg2) {
    s32 i;
    Zako *z;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        z = &D_800E6A20_zako[i];
        if (arg0->slot == i) continue;
        if (z->type != arg1) continue;
        if (((z->flags.w >> 4) & 1) != arg2) continue;
        if (z->homeX != arg0->homeX) continue;
        if (*(s32 *)&z->homeY != *(s32 *)&arg0->homeY) continue;
        return z;
    }
    return 0;
}
