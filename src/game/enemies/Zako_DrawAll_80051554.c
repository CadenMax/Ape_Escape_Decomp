#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern ZakoCtl D_800E7890_zakoCtl;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Zako_Draw_80051C20(Zako *);
extern void Zako_UpdateHidden_80051A48(Zako *);

// For each active enemy (flags bit 4): visibility test on the point half its height above its position (Obj_IsOffscreen_80051430; flags bit 2 set while off screen);
// on screen with a nonzero size it is drawn (Zako_Draw_80051C20); otherwise Zako_UpdateHidden_80051A48
// only poses it (when flags bit 13 and size are set) and updates its room object.
void Zako_DrawAll_80051554(void) {
    Zako *p;
    s32 i;
    u32 flags;
    u32 mask;
    s16 t;

    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        mask = ~4;
        p = &D_800E6A20_zako[i];
        flags = p->flags.w | 4;
        p->flags.w = flags;

        if ((flags >> 4) & 1) {
            t = p->height;
            if (Obj_IsOffscreen_80051430(&p->posX, t / 2, (flags >> 9) & 1) == 0) {
                p->flags.w &= mask;

                if (p->size != 0) {
                    Zako_Draw_80051C20(p);
                    continue;
                }
            }

            Zako_UpdateHidden_80051A48(p);
        }
    }
}
