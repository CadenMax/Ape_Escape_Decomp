#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D2_rand2;
extern void ZakoAI_Type37_SetAnim_8013D080(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

// Reacts to status == 2 (SE 0xB9), contact kind 1, and monkeySignal monkey signals 1 (toggle) and 3 (random anim 3/4); always clears monkeySignal.
void ZakoAI_Type37_HandleSignals_8013D0EC(Zako *e) {
    s32 flags;
    s32 sel;
    u8 t;

    if ((u16)e->status == 2) {
        t = e->anim;
        if (t != 5) {
            if ((t == 0) || (t == 7)) {
                ZakoAI_Type37_SetAnim_8013D080(e, 7);
            } else {
                ZakoAI_Type37_SetAnim_8013D080(e, 5);
            }

            Obj_PlaySE_80055424(e, 0xB9);
            e->monkeySignal = 0;
            return;
        }
    }

    if ((e->state == 1) && (((u32) e->contact >> 28) == 1)) {
        sel = (e->anim == 0) ? 6 : 3;
        ZakoAI_Type37_SetAnim_8013D080(e, sel);
        e->monkeySignal = 0;
        return;
    }

    switch (e->monkeySignal) {
    case 1:
        flags = e->flags.w;
        if (!(flags & 1)) {
            e->flags.w = flags | 1;
            ZakoAI_Type37_SetAnim_8013D080(e, 1);
        } else {
            e->flags.w = flags & ~1;

            if ((u32) (e->anim - 2) < 2U) {
                ZakoAI_Type37_SetAnim_8013D080(e, 5);
            }
        }
        break;
    case 3:
        if ((u32) (e->anim - 3) >= 2U) {
            D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
            sel = ((s32) (((u32) (D_800AE9D2_rand2 >> 8) * 5) >> 7) < 5) ? 3 : 4;
            ZakoAI_Type37_SetAnim_8013D080(e, sel);
        }
        break;
    }

    e->monkeySignal = 0;
}
