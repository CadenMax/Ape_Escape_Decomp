#include "ctx.h"
#include "zako.h"

typedef struct D_801413F0_s {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
} D_801413F0_s;

extern D_801413F0_s D_801413F0_type20Stack;
extern u8 D_800E7861_zakoGenLive;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type20_ResetSegmentHomes_8013E600(void);
extern void ZakoAI_Type20_StopLoopSE_8013E5BC(Zako *);

void ZakoAI_Type20_HandleHit_8013E680(Zako *self) {
    if (D_801413F0_type20Stack.newHit != 0) {
        D_801413F0_type20Stack.newHit = 0;
        switch (D_801413F0_type20Stack.hitState) {
        case 1:
            self->state = 4;
            Obj_Countdown_800558AC(self, 0x14);
            Obj_PlaySE_80055424(self, 0xB1);
            ZakoAI_Type20_StopLoopSE_8013E5BC(self);
            break;
        case 2:
            self->state = 5;
            if (D_800E7861_zakoGenLive == 0) {
                Obj_Countdown_800558AC(self, 0x50);
                Zako_DisableCollision_80051E54(self);
            } else {
                Obj_Countdown_800558AC(self, 5);
                self->unk8F = 0;
                ZakoAI_Type20_ResetSegmentHomes_8013E600();
            }
            ZakoAI_Type20_StopLoopSE_8013E5BC(self);
            break;
        }
    }
}
