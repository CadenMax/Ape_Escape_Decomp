#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 end;                            // Zako.animTable entry: last frame
} Anim;

extern void ZakoAI_Type14_Init_8013ED0C(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type14_AddBodyHitSphere_8013EBBC(Zako *, s16, s16, s16);
extern void ZakoAI_Type14_StartExplode_8013ED7C(Zako *);
extern void ZakoAI_Type14_Circle_8013EE70(Zako *);
extern s32 ZakoAI_Type14_ExplosionStep_8013EC28(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

// ZAKO type 0x14 (level 5: D_800A8290_rooms gives level 5 for rooms 0x0B-0x0E; the explosion was run in the game in Dark Ruins, ledger 2026-10-08-ingame-tests-round2 L8): circles home; once velY > 0 during knockback it runs StartExplode, then each time its
// animation reaches the last frame (it is put back one frame) runs one ExplosionStep, a hit sphere of radius
// step * 0x118 / 8; after step 8 it is killed and drops its items.
void ZakoAI_Type14_Update_8013EF54(Zako *self) {
    u16 endFrame;

    if (!((self->flags.w >> 3) & 1)) {
        ZakoAI_Type14_Init_8013ED0C();
        self->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(self, self->radius);

    if (!((self->flags.w >> 2) & 1)) {
        ZakoAI_Type14_AddBodyHitSphere_8013EBBC(self, self->rootTrans[0], self->rootTrans[1], self->rootTrans[2]);
    }

    if (self->kbMode != 0) {
        if (self->velY > 0) {
            ZakoAI_Type14_StartExplode_8013ED7C(self);
        }

        return;
    }

    switch (self->state) {
    case 1:
        ZakoAI_Type14_Circle_8013EE70(self);
        return;
    case 2:
        endFrame = ((Anim *)self->animTable)[self->anim].end;
        if (self->animFrame == endFrame) {
            self->unk8F++;
            self->animFrame = endFrame - 1;

            if (ZakoAI_Type14_ExplosionStep_8013EC28(self, 8, self->unk8F) != 0) {
                Zako_Kill_80051EB8(self, 1);
                Zako_DropItems_8005218C(self);
            }
        }

        return;
    }
}
