#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct Thing2 {
    s16 x;
    s16 y;
    s16 z;
} Thing2;

extern ZakoType07Collider D_80140B80_type07BackCollider;
extern Thing2 D_80140BB8_type07BackTarget;
extern s32 D_80140BC0_type07BackTargetOn;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Collision_Set_80071EA4(s32, ZakoType07Collider *, Zako *);
extern void Target_Add_8007CDE8(Thing2 *);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);

void ZakoAI_Type07_Init_8013DA40(Zako *z) {
    z->shadowSize = 0x258;
    z->radius = 0x1F4;
    z->viewRadius = 0x44C;
    z->turnSpeed = 0xB;
    z->life = 0xA;
    z->flags.w = (z->flags.w & ~0x1000) | 0x200;
    Zako_WarpToPathPoint_80058658(z, 0);
    Zako_FacePathPoint_8005868C(z, 1);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 3, 0x2A);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 3, 0x2D);
    z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x400000;
    z->unkBE = z->posY;
    D_80140B80_type07BackCollider.radius = 0x96;
    D_80140B80_type07BackCollider.height = 0x12C;
    D_80140B80_type07BackCollider.attack = 0;
    D_80140B80_type07BackCollider.collFlags = -0x7EFD;
    D_80140BB8_type07BackTarget.x = z->posX;
    D_80140B80_type07BackCollider.x = D_80140BB8_type07BackTarget.x;
    D_80140BB8_type07BackTarget.y = z->posY - 0x4B0;
    D_80140B80_type07BackCollider.y = D_80140BB8_type07BackTarget.y;
    D_80140BB8_type07BackTarget.z = z->posZ;
    D_80140B80_type07BackCollider.z = D_80140BB8_type07BackTarget.z;
    Collision_Set_80071EA4(4, &D_80140B80_type07BackCollider, z);
    Target_Add_8007CDE8(&D_80140BB8_type07BackTarget);
    Zako_SpawnType_80056BE4(0x1B, 0, z->slot);
    D_80140BC0_type07BackTargetOn = 1;
}
