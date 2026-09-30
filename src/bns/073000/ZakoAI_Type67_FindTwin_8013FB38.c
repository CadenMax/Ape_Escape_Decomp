#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

Zako *ZakoAI_Type67_FindTwin_8013FB38(Zako *arg0, s32 arg1, s32 arg2) {
    s32 i;
    Zako *p;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        p = &D_800E6A20_zako[i];
        if (arg0->slot == i) continue;
        if (p->type != arg1) continue;
        if (((p->flags.w >> 4) & 1) != arg2) continue;
        if (p->homeX != arg0->homeX) continue;
        if (*(s32 *)&p->homeY != *(s32 *)&arg0->homeY) continue;
        return p;
    }
    return 0;
}
