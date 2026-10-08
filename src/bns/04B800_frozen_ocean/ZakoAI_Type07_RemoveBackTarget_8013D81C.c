#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

extern ZakoType07Collider D_80140B80_type07BackCollider;
extern u8 D_80140BB8_type07BackTarget[];
extern s32 D_80140BC0_type07BackTargetOn;

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);

void ZakoAI_Type07_RemoveBackTarget_8013D81C(Zako *z) {
    Collision_Remove_80072078(&D_80140B80_type07BackCollider);
    Target_Remove_8007CE24(D_80140BB8_type07BackTarget);
    Zako_SetTypeModel_80052058(z, 0x80);
    z->status = 1;
    D_80140BC0_type07BackTargetOn = 0;
}
