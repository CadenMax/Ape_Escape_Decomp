#include "ctx.h"
#include "zako.h"

typedef struct Unk80141788 {
    u8 pad00[0x5C];
    u16 animFrame;                      // 0x5C animation frame of part 0 (stepped here as the emerge frame count)
} Unk80141788;

extern Unk80141788 D_80141788_type42Parts;

extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type42_EmergeEffect_8013E4D8(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);

s32 ZakoAI_Type42_Emerge_8013E5C0(Zako *z) {
    Unk80141788 *p = &D_80141788_type42Parts;
    u16 count;

    switch (z->unk8F) {
    case 0:
        count = p->animFrame + 1;
        p->animFrame = count;

        if (count == 1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
        } else if (count == 0x18) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            Obj_PlaySE_80055424(z, 0x5C);
        }

        if (p->animFrame < 0x14) {
            ZakoAI_Type42_EmergeEffect_8013E4D8(z, 0);
        } else {
            ZakoAI_Type42_EmergeEffect_8013E4D8(z, 1);
        }

        if (p->animFrame >= 0x27) {
            z->size = 0xA;
            z->unk8F = 1;
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
            Zako_EnableCollision_80051DEC(z);
            Obj_Countdown_800558AC(z, 0xD);
        }

        return 0;
    case 1:
        ZakoAI_Type42_EmergeEffect_8013E4D8(z, 1);
        z->posY -= 8;

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            z->unk8F = 2;
        }

        return 0;
    case 2:
        if (p->animFrame >= 0x37) {
            return 1;
        }

        count = p->animFrame + 1;
        p->animFrame = count;

        if (count == 0x18) {
            Obj_PlaySE_80055424(z, 0x5E);
        }

        return 0;
    }

    return 0;
}
