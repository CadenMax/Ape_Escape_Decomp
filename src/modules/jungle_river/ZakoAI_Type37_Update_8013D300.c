#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Unk88;

extern void ZakoAI_Type37_Init_8013D274(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type37_HandleSignals_8013D0EC(Zako *);
extern s32 Player_WithinXZ_80057114(s16, s16, s32);
extern void ZakoAI_Type37_SetAnim_8013D080(Zako *, s32);

// ZAKO type 0x37 (D_800AF430_zakoHandlers[0x37]): animation-only enemy driven by hits (status 2), Spike's touch (contact kind 1), Spike leaving 0x400 of its home, and monkey signals in monkeySignal (Zako_SignalBySpawn_80052CC0).
void ZakoAI_Type37_Update_8013D300(Zako *z) {
    u8 animId;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type37_Init_8013D274();
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type37_HandleSignals_8013D0EC(z);

    switch (z->state) {
    case 1:
        if (z->anim == 0) {
            if (Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x400) == 0) {
                ZakoAI_Type37_SetAnim_8013D080(z, 1);
            }
        }
        break;
    case 2:
        if (z->animFrame >= ((Unk88 *)z->animTable)[z->anim].end) {
            z->state = 1;
            animId = z->anim;
            if (animId == 5 || animId == 7 || animId == 6) {
                z->anim = 0;
                z->animFrame = ((Unk88 *)z->animTable)[0].start;
            } else {
                z->anim = 2;
                z->animFrame = ((Unk88 *)z->animTable)[2].start;
            }
        }
        break;
    }
}
