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

void ZakoAI_Type07_CheckBackHit_8013D870(Zako *z) {
    if (z->life != 0) {
        UnkD_80140B80 *col = &D_80140B80_type07BackCollider;

        if ((col->unk2C.w >> 0x1C) == 0xB) {
            if (Zako_TakeDamage_800525C0(z, Collision_GetShape_800721D0(col->unk2C.h & 0xFFF)) != 0) {
                ZakoAI_Type07_BurstDebris_8013D16C(z);
                Obj_PlaySE_80055424(z, 0x4D);
                ZakoAI_Type07_RemoveBackTarget_8013D81C(z);
                return;
            }
            z->state = 4;
            Obj_Countdown_800558AC(z, 0x1E);
            Obj_PlaySE_80055424(z, 0x6A);
        }
    }
}
