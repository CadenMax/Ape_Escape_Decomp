#include "ctx.h"
#include "zako.h"

typedef struct Half {
    s8 b[8];
} Half;

typedef struct Anim {
    Half h[2];
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Anim;

extern Anim *D_80144F34_fxSlots;
extern Zako D_800E6A20_zako[];
extern void TrickCastle_DrawFadeQuad_8013D230(Half *, s32, s32, s32);

void TrickCastle_FxRibbon_8013D628(Anim *arg0) {
    Half sp[4];
    Anim *other;
    s32 mode;

    other = &D_80144F34_fxSlots[arg0->unk11];
    mode = 4;
    if (other->unk10 != 0) {
        sp[0] = arg0->h[0];
        sp[1] = arg0->h[1];
        sp[2] = other->h[0];
        sp[3] = other->h[1];
        if (D_800E6A20_zako[arg0->unk12].type == 0x3C) {
            mode = 8;
        }
        TrickCastle_DrawFadeQuad_8013D230(sp, arg0->unk10 - 1, other->unk10 - 1, mode);
    }
}
