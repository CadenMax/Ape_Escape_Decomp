#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

extern void ZakoAI_Type37_Init_8013D274(void);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type37_HandleSignals_8013D0EC(Zako *);
extern s32 Player_WithinXZ_80057114(s16, s16, s32);
extern void ZakoAI_Type37_SetAnim_8013D080(Zako *, s32);

// ZAKO type 0x37 (D_800AF430_zakoHandlers[0x37]): animation-only enemy driven by hits and by monkey signals in unkCF (Zako_SignalBySpawn_80052CC0).
void ZakoAI_Type37_Update_8013D300(Zako *arg0) {
    u8 t;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type37_Init_8013D274();
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type37_HandleSignals_8013D0EC(arg0);
    switch (arg0->state) {
    case 1:
        if (arg0->anim == 0) {
            if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x400) == 0) {
                ZakoAI_Type37_SetAnim_8013D080(arg0, 1);
            }
        }
        break;
    case 2:
        if (arg0->animFrame >= ((Unk88 *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 1;
            t = arg0->anim;
            if (t == 5 || t == 7 || t == 6) {
                arg0->anim = 0;
                arg0->animFrame = ((Unk88 *)arg0->animTable)[0].unk0;
            } else {
                arg0->anim = 2;
                arg0->animFrame = ((Unk88 *)arg0->animTable)[2].unk0;
            }
        }
        break;
    }
}
