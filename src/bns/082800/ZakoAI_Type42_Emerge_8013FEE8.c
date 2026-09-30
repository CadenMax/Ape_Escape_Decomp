#include "ctx.h"
#include "zako.h"

typedef struct Globals {
    u8 unk00[0x5C];
    u16 unk5C;
} Globals;

extern Globals D_80144690_type42Parts;

extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type42_EmergeFX_8013FE00(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);

s32 ZakoAI_Type42_Emerge_8013FEE8(Zako *arg0) {
    Globals *g = &D_80144690_type42Parts;

    switch (arg0->unk8F) {
    case 0:
        g->unk5C++;
        if (g->unk5C == 1) {
            arg0->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &arg0->posX);
        } else if (g->unk5C == 0x18) {
            Sound_FreeLoopSlot_800881F8(arg0->loopSE);
            Obj_PlaySE_80055424(arg0, 0x5C);
        }
        if (g->unk5C < 0x14) {
            ZakoAI_Type42_EmergeFX_8013FE00(arg0, 0);
        } else {
            ZakoAI_Type42_EmergeFX_8013FE00(arg0, 1);
        }
        if (g->unk5C >= 0x27) {
            arg0->size = 0xA;
            arg0->unk8F = 1;
            arg0->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &arg0->posX);
            Zako_EnableCollision_80051DEC(arg0);
            Obj_Countdown_800558AC(arg0, 0xD);
            return 0;
        }
        return 0;
    case 1:
        ZakoAI_Type42_EmergeFX_8013FE00(arg0, 1);
        arg0->posY -= 8;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(arg0->loopSE);
            arg0->unk8F = 2;
        }
        return 0;
    case 2:
        if (g->unk5C >= 0x37) {
            return 1;
        }
        g->unk5C++;
        if (g->unk5C == 0x18) {
            Obj_PlaySE_80055424(arg0, 0x5E);
        }
        return 0;
    }
    return 0;
}
