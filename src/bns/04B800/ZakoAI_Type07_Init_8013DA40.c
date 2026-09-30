#include "ctx.h"
#include "zako.h"

typedef struct Thing {
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad0C[0x20 - 0x0C];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Thing;

typedef struct Thing2 {
    s16 x;
    s16 y;
    s16 z;
} Thing2;

extern Thing D_80140B80_type07BackCollider;
extern Thing2 D_80140BB8_type07BackTarget;
extern s32 D_80140BC0_type07BackTargetOn;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Collision_Set_80071EA4(s32, Thing *, Zako *);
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
    D_80140B80_type07BackCollider.unk20 = 0x96;
    D_80140B80_type07BackCollider.unk22 = 0x12C;
    D_80140B80_type07BackCollider.unk24 = 0;
    D_80140B80_type07BackCollider.unk26 = -0x7EFD;
    D_80140BB8_type07BackTarget.x = z->posX;
    D_80140B80_type07BackCollider.vx = D_80140BB8_type07BackTarget.x;
    D_80140BB8_type07BackTarget.y = z->posY - 0x4B0;
    D_80140B80_type07BackCollider.vy = D_80140BB8_type07BackTarget.y;
    D_80140BB8_type07BackTarget.z = z->posZ;
    D_80140B80_type07BackCollider.vz = D_80140BB8_type07BackTarget.z;
    Collision_Set_80071EA4(4, &D_80140B80_type07BackCollider, z);
    Target_Add_8007CDE8(&D_80140BB8_type07BackTarget);
    Zako_SpawnType_80056BE4(0x1B, 0, z->slot);
    D_80140BC0_type07BackTargetOn = 1;
}
