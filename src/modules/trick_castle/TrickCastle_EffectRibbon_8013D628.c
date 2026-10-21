#include "ctx.h"
#include "zako.h"

typedef struct Half {
    s8 b[8];
} Half;

typedef struct Anim {
    Half h[2];
    s8 timer;                           // frames left; passed (minus 1) as the fade of each edge
    s8 prev;                            // slot of the entry the ribbon joins
    s8 zakoSlot;                        // owning zako slot (type 0x3C draws mode 8)
    s8 unk13;
} Anim;

extern Anim *D_80144F34_effectSlots;
extern Zako D_800E6A20_zako[];
extern void TrickCastle_DrawFadeQuad_8013D230(Half *, s32, s32, s32);

void TrickCastle_EffectRibbon_8013D628(Anim *fx) {
    Half quad[4];
    Anim *other;
    s32 mode;

    other = &D_80144F34_effectSlots[fx->prev];
    mode = 4;

    if (other->timer != 0) {
        quad[0] = fx->h[0];
        quad[1] = fx->h[1];
        quad[2] = other->h[0];
        quad[3] = other->h[1];

        if (D_800E6A20_zako[fx->zakoSlot].type == 0x3C) {
            mode = 8;
        }

        TrickCastle_DrawFadeQuad_8013D230(quad, fx->timer - 1, other->timer - 1, mode);
    }
}
