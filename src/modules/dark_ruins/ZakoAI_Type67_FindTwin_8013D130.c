#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

Zako *ZakoAI_Type67_FindTwin_8013D130(Zako *self, s32 type, s32 active) {
    s32 i;
    Zako *z;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        z = &D_800E6A20_zako[i];

        if (self->slot == i) continue;

        if (z->type != type) continue;

        if (((z->flags.w >> 4) & 1) != active) continue;

        if (z->homeX != self->homeX) continue;

        if (*(s32 *)&z->homeY != *(s32 *)&self->homeY) continue;
        return z;
    }

    return 0;
}
