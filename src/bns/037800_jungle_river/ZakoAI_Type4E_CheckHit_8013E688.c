#include "ctx.h"
#include "zako.h"

typedef struct Unk8013E688 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Unk8013E688;

extern Unk8013E688 *Collision_GetShape_800721D0(int);
extern void Effect_Hit_8006B42C(u16 *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_TakeDamage_800525C0(Zako *, Unk8013E688 *);
extern void Zako_LoadModel_80052058(Zako *, int);

void ZakoAI_Type4E_CheckHit_8013E688(Zako *z) {
    u16 pos[3];
    Unk8013E688 *shape;

    if ((z->contact >> 0x1C) == 0xB) {
        shape = Collision_GetShape_800721D0((u16) z->contact & 0xFFF);
        pos[0] = shape->unk0;
        pos[1] = shape->unk4;
        pos[2] = shape->unk8;
        Effect_Hit_8006B42C(pos);
        Obj_PlaySE_80055424(z, 0xB7);
        Zako_TakeDamage_800525C0(z, Collision_GetShape_800721D0((u16) z->contact & 0xFFF));
        z->hitFlash = 0x14;
        if (z->life == 0) {
            z->state = 6;
            z->anim = 4;
            z->animFrame = z->animTable[8];
            Zako_LoadModel_80052058(z, 0x78);
            Obj_PlaySE_80055424(z, 0xB8);
        } else {
            Obj_PlaySE_80055424(z, 0xB6);
        }
    }
}
