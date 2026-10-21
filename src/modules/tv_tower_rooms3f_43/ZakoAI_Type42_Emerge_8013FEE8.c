#include "ctx.h"
#include "zako.h"

typedef struct Globals {
    u8 unk00[0x5C];
    u16 animFrame;                      // part 0's animation frame; Emerge also uses it as its timer (to 0x37)
} Globals;

extern Globals D_80144690_type42Parts;

extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type42_EmergeEffect_8013FE00(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);

s32 ZakoAI_Type42_Emerge_8013FEE8(Zako *z) {
    Globals *g = &D_80144690_type42Parts;

    switch (z->unk8F) {
    case 0:
        g->animFrame++;
        if (g->animFrame == 1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
        } else if (g->animFrame == 0x18) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            Obj_PlaySE_80055424(z, 0x5C);
        }

        if (g->animFrame < 0x14) {
            ZakoAI_Type42_EmergeEffect_8013FE00(z, 0);
        } else {
            ZakoAI_Type42_EmergeEffect_8013FE00(z, 1);
        }

        if (g->animFrame >= 0x27) {
            z->size = 0xA;
            z->unk8F = 1;
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
            Zako_EnableCollision_80051DEC(z);
            Obj_Countdown_800558AC(z, 0xD);
            return 0;
        }

        return 0;
    case 1:
        ZakoAI_Type42_EmergeEffect_8013FE00(z, 1);
        z->posY -= 8;

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            z->unk8F = 2;
        }

        return 0;
    case 2:
        if (g->animFrame >= 0x37) {
            return 1;
        }

        g->animFrame++;
        if (g->animFrame == 0x18) {
            Obj_PlaySE_80055424(z, 0x5E);
        }

        return 0;
    }

    return 0;
}
