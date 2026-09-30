#include "ctx.h"
#include "zako.h"

typedef union UnkWord {
    u32 w;
    u16 h;
} UnkWord;

typedef struct UnkD_80140B80 {
    u8 pad0[0x2C];
    UnkWord unk2C;
} UnkD_80140B80;

extern UnkD_80140B80 D_80140B80_type07BackCollider;

extern s32 Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void ZakoAI_Type07_BurstDebris_8013D16C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type07_RemoveBackTarget_8013D81C(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type07_CheckBackHit_8013D870(Zako *arg0) {
    if (arg0->life != 0) {
        UnkD_80140B80 *p = &D_80140B80_type07BackCollider;

        if ((p->unk2C.w >> 0x1C) == 0xB) {
            if (Zako_TakeDamage_800525C0(arg0, Collision_GetShape_800721D0(p->unk2C.h & 0xFFF)) != 0) {
                ZakoAI_Type07_BurstDebris_8013D16C(arg0);
                Obj_PlaySE_80055424(arg0, 0x4D);
                ZakoAI_Type07_RemoveBackTarget_8013D81C(arg0);
                return;
            }
            arg0->state = 4;
            Obj_Countdown_800558AC(arg0, 0x1E);
            Obj_PlaySE_80055424(arg0, 0x6A);
        }
    }
}
