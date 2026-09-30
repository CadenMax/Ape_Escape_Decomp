#include "ctx.h"
#include "zako.h"

typedef struct D_801413F0_s {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} D_801413F0_s;

extern D_801413F0_s D_801413F0_type20Stack;
extern u8 D_800E7861_zakoGenLive;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type20_ResetSegmentHomes_8013E600(void);
extern void ZakoAI_Type20_StopLoopSE_8013E5BC(Zako *);

void ZakoAI_Type20_HandleHit_8013E680(Zako *arg0) {
    if (D_801413F0_type20Stack.unk14 != 0) {
        D_801413F0_type20Stack.unk14 = 0;
        switch (D_801413F0_type20Stack.unk00) {
        case 1:
            arg0->state = 4;
            Obj_Countdown_800558AC(arg0, 0x14);
            Obj_PlaySE_80055424(arg0, 0xB1);
            goto block_8;
        case 2:
            arg0->state = 5;
            if (D_800E7861_zakoGenLive == 0) {
                Obj_Countdown_800558AC(arg0, 0x50);
                Zako_DisableCollision_80051E54(arg0);
            } else {
                Obj_Countdown_800558AC(arg0, 5);
                arg0->unk8F = 0;
                ZakoAI_Type20_ResetSegmentHomes_8013E600();
            }
block_8:
            ZakoAI_Type20_StopLoopSE_8013E5BC(arg0);
            break;
        }
    }
}
