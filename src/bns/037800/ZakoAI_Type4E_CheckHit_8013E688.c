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

void ZakoAI_Type4E_CheckHit_8013E688(Zako *arg0) {
    u16 sp10[3];
    Unk8013E688 *temp;

    if ((arg0->contact >> 0x1C) == 0xB) {
        temp = Collision_GetShape_800721D0((u16) arg0->contact & 0xFFF);
        sp10[0] = temp->unk0;
        sp10[1] = temp->unk4;
        sp10[2] = temp->unk8;
        Effect_Hit_8006B42C(sp10);
        Obj_PlaySE_80055424(arg0, 0xB7);
        Zako_TakeDamage_800525C0(arg0, Collision_GetShape_800721D0((u16) arg0->contact & 0xFFF));
        arg0->hitFlash = 0x14;
        if (arg0->life == 0) {
            arg0->state = 6;
            arg0->anim = 4;
            arg0->animFrame = arg0->animTable[8];
            Zako_LoadModel_80052058(arg0, 0x78);
            Obj_PlaySE_80055424(arg0, 0xB8);
        } else {
            Obj_PlaySE_80055424(arg0, 0xB6);
        }
    }
}
