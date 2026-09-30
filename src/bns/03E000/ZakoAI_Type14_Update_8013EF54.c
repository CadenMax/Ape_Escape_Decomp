#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

extern void ZakoAI_Type14_Init_8013ED0C(void);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type14_AddBodyHitSphere_8013EBBC(Zako *, s16, s16, s16);
extern void ZakoAI_Type14_StartExplode_8013ED7C(Zako *);
extern void ZakoAI_Type14_Circle_8013EE70(Zako *);
extern s32 ZakoAI_Type14_ExplosionStep_8013EC28(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

// ZAKO type 0x14 (level 5): circles home; after being knocked back it explodes with a growing hit sphere.
void ZakoAI_Type14_Update_8013EF54(Zako *arg0) {
    u16 temp;

    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type14_Init_8013ED0C();
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (!((arg0->flags.w >> 2) & 1)) {
        ZakoAI_Type14_AddBodyHitSphere_8013EBBC(arg0, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2]);
    }
    if (arg0->kbMode != 0) {
        if (arg0->velY > 0) {
            ZakoAI_Type14_StartExplode_8013ED7C(arg0);
        }
        return;
    }
    switch (arg0->state) {
    case 1:
        ZakoAI_Type14_Circle_8013EE70(arg0);
        return;
    case 2:
        temp = ((Anim *)arg0->animTable)[arg0->anim].unk2;
        if (arg0->animFrame == temp) {
            arg0->unk8F++;
            arg0->animFrame = temp - 1;
            if (ZakoAI_Type14_ExplosionStep_8013EC28(arg0, 8, arg0->unk8F) != 0) {
                Zako_Kill_80051EB8(arg0, 1);
                Zako_DropItems_8005218C(arg0);
            }
        }
        return;
    }
}
