#include "ctx.h"
#include "zako.h"

typedef struct Unk88Struct {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Unk88Struct;

extern Zako *D_80140D4C_type39;
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type22_JoinOrbit_8013FF58(Zako *z) {
    s32 angle;

    z->areaRadius = D_80140D4C_type39->areaRadius - 0x200;
    z->homeX = D_80140D4C_type39->homeX;
    z->homeZ = D_80140D4C_type39->homeZ;
    Zako_InitOrbit_80055F3C(z, 0x28);
    ZakoAI_Type22_PickOrbitSide_8013FEF0(z);
    angle = Math_AngleXZ_80046360(z->posX - D_80140D4C_type39->homeX, z->posZ - D_80140D4C_type39->homeZ);
    z->orbitAngle = angle % 0x1000;
    z->state = 2;
    z->anim = 3;
    z->animFrame = ((Unk88Struct *)z->animTable)->anim3Start;
    Obj_Countdown_800558AC(z, 0x14);
}
