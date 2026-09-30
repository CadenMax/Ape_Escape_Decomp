#include "ctx.h"
#include "zako.h"

typedef struct Unk88Struct {
    char pad0[0xC];
    u16 unkC;
} Unk88Struct;

extern Zako *D_80140D4C_type39;
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type22_JoinOrbit_8013FF58(Zako *arg0) {
    s32 temp;

    arg0->areaRadius = D_80140D4C_type39->areaRadius - 0x200;
    arg0->homeX = D_80140D4C_type39->homeX;
    arg0->homeZ = D_80140D4C_type39->homeZ;
    Zako_InitOrbit_80055F3C(arg0, 0x28);
    ZakoAI_Type22_PickOrbitSide_8013FEF0(arg0);
    temp = Math_AngleXZ_80046360(arg0->posX - D_80140D4C_type39->homeX, arg0->posZ - D_80140D4C_type39->homeZ);
    arg0->orbitAngle = temp % 0x1000;
    arg0->state = 2;
    arg0->anim = 3;
    arg0->animFrame = ((Unk88Struct *)arg0->animTable)->unkC;
    Obj_Countdown_800558AC(arg0, 0x14);
}
