#include "ctx.h"
#include "zako.h"

typedef struct Frame {
    s16 unk0;
    u16 end;                            // Zako.animTable entry: last frame
} Frame;

extern void ZakoAI_Type14_Init_8013F5D4(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type14_AddBodyHitSphere_8013F484(Zako *, s16, s16, s16);
extern void ZakoAI_Type14_StartExplode_8013F644(Zako *);
extern void ZakoAI_Type14_Circle_8013F738(Zako *);
extern s32 ZakoAI_Type14_ExplosionStep_8013F4F0(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

// ZAKO type 0x14 (level 21): circles home; once knocked back and falling (velY > 0) it runs StartExplode / ExplosionStep (a growing hit sphere), then dies and drops its items.
void ZakoAI_Type14_Update_8013F7E0(Zako *z) {
    u16 end;

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type14_Init_8013F5D4(); // takes z; it arrives through a0
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (!((z->flags.w >> 2) & 1)) {
        ZakoAI_Type14_AddBodyHitSphere_8013F484(z, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2]);
    }

    if (z->kbMode != 0) {
        if (z->velY > 0) {
            ZakoAI_Type14_StartExplode_8013F644(z);
        }

        return;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type14_Circle_8013F738(z);
        return;
    case 2:
        end = ((Frame *)z->animTable)[z->anim].end;
        if (z->animFrame == end) {
            z->unk8F++;
            z->animFrame = end - 1;

            if (ZakoAI_Type14_ExplosionStep_8013F4F0(z, 8, z->unk8F) != 0) {
                Zako_Kill_80051EB8(z, 1);
                Zako_DropItems_8005218C(z);
            }
        }

        return;
    }
}
