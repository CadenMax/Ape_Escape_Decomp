#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    s16 unk0;
    u16 end;                            // Zako.animTable entry: last frame
} SubEntry;

extern void ZakoAI_Type14_Init_8013EE80();
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type14_AddHitSphere_8013ED30(Zako *, s16, s16, s16);
extern void ZakoAI_Type14_StartExplode_8013EEF0(Zako *);
extern void ZakoAI_Type14_Orbit_8013EFE4(Zako *);
extern s32 ZakoAI_Type14_Explode_8013ED9C(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

// Orbits its home. During knockback, once velY > 0 (falling), it starts the explosion: anim 3 plays to its end, then a hit sphere grows over 8 frames, then it removes itself and drops its items.
void ZakoAI_Type14_Update_8013F08C(Zako *z) {
    u16 end;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type14_Init_8013EE80();
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (((z->flags.w >> 2) & 1) == 0) {
        ZakoAI_Type14_AddHitSphere_8013ED30(z, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2]);
    }

    if (z->kbMode != 0) {
        if (z->velY > 0) {
            ZakoAI_Type14_StartExplode_8013EEF0(z);
        }

        return;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type14_Orbit_8013EFE4(z);
        return;
    case 2:
        end = ((SubEntry *)z->animTable)[z->anim].end;
        if (z->animFrame == end) {
            z->unk8F = z->unk8F + 1;
            z->animFrame = end - 1;

            if (ZakoAI_Type14_Explode_8013ED9C(z, 8, z->unk8F) != 0) {
                Zako_Kill_80051EB8(z, 1);
                Zako_DropItems_8005218C(z);
            }
        }

        return;
    }
}
