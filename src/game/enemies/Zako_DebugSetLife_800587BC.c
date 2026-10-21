#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern ZakoCtl D_800E7890_zakoCtl;

s32 Zako_DebugSetLife_800587BC(s32 life) {
    s32 i;

    if (life == 0) {
        return 0;
    }

    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        D_800E6A20_zako[i].life = life;
    }

    return 0;
}
