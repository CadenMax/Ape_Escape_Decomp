#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];

Zako *ZakoAI_Type67_FindTwin_8013FB38(Zako *z, s32 type, s32 active) {
    s32 i;
    Zako *other;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        other = &D_800E6A20_zako[i];

        if (z->slot == i) continue;

        if (other->type != type) continue;

        if (((other->flags.w >> 4) & 1) != active) continue;

        if (other->homeX != z->homeX) continue;

        if (*(s32 *)&other->homeY != *(s32 *)&z->homeY) continue;
        return other;
    }

    return 0;
}
