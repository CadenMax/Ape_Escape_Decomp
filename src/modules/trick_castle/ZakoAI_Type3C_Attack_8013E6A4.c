#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} SubStruct;

extern s32 ZakoAI_Type3C_SwingFrame_8013E500(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type3C_FrameSE_8013E654(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 TrickCastle_AddEffect_8013D54C(s32, s32, s32, s32, s32);
extern void ZakoAI_Type3C_CheckHit_8013E1F4(Zako *, s32);

void ZakoAI_Type3C_Attack_8013E6A4(Zako *e) {
    s32 swinging;

    if (e->anim == 0xB) {
        swinging = ZakoAI_Type3C_SwingFrame_8013E500(e, 0x14, 0x1F, 0x23, 0x14);

        if (e->animFrame == ((SubStruct *)e->animTable)[e->anim].start + 0x23) {
            if (!(e->flags.w & 1)) {
                Obj_PlaySE_80055424(e, 0x67);
            }
        }

        ZakoAI_Type3C_FrameSE_8013E654(e, -1, 0x1F);
    } else {
        swinging = 1;
        ZakoAI_Type3C_SwingFrame_8013E500(e, 0, 0x24, 0x2B, 0x1A);
        ZakoAI_Type3C_FrameSE_8013E654(e, 0x23, -1);
    }

    e->unkDE = TrickCastle_AddEffect_8013D54C(0, e->slot, e->attach1, e->attach0, e->unkDE);
    ZakoAI_Type3C_CheckHit_8013E1F4(e, swinging);
}
