#include "ctx.h"
#include "zako.h"

typedef struct Unk7890 {
    u8 pad00[0x10];
    s16 unk10;
} Unk7890;

extern Zako D_800E6A20_zako[];
extern Unk7890 D_800E7890_zakoCtl;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Zako_Draw_80051C20(Zako *);
extern void Zako_UpdateHidden_80051A48(Zako *);

// For each enemy: visibility test on its position and radius (Obj_IsOffscreen_80051430),
// then draws it (Zako_UpdateHidden_80051A48); hidden ones with +0xC8 set go to Zako_Draw_80051C20.
void Zako_DrawAll_80051554(void) {
    Zako *p;
    s32 i;
    u32 flags;
    u32 mask;
    s16 t;

    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        mask = ~4;
        p = &D_800E6A20_zako[i];
        flags = p->flags.w | 4;
        p->flags.w = flags;
        if ((flags >> 4) & 1) {
            t = p->viewRadius;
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
