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

void ZakoAI_Type07_Init_8013DA40(Zako *arg0) {
    arg0->shadowSize = 0x258;
    arg0->radius = 0x1F4;
    arg0->viewRadius = 0x44C;
    arg0->turnSpeed = 0xB;
    arg0->life = 0xA;
    arg0->flags.w = (arg0->flags.w & ~0x1000) | 0x200;
    Zako_WarpToPathPoint_80058658(arg0, 0);
    Zako_FacePathPoint_8005868C(arg0, 1);
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->flags.w |= 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 3, 0x2A);
    arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 3, 0x2D);
    arg0->flags.w = (arg0->flags.w & 0xFF3FFFFF) | 0x400000;
    arg0->unkBE = arg0->posY;
    D_80140B80_type07BackCollider.unk20 = 0x96;
    D_80140B80_type07BackCollider.unk22 = 0x12C;
    D_80140B80_type07BackCollider.unk24 = 0;
    D_80140B80_type07BackCollider.unk26 = -0x7EFD;
    D_80140BB8_type07BackTarget.x = arg0->posX;
    D_80140B80_type07BackCollider.vx = D_80140BB8_type07BackTarget.x;
    D_80140BB8_type07BackTarget.y = arg0->posY - 0x4B0;
    D_80140B80_type07BackCollider.vy = D_80140BB8_type07BackTarget.y;
    D_80140BB8_type07BackTarget.z = arg0->posZ;
    D_80140B80_type07BackCollider.vz = D_80140BB8_type07BackTarget.z;
    Collision_Set_80071EA4(4, &D_80140B80_type07BackCollider, arg0);
    Target_Add_8007CDE8(&D_80140BB8_type07BackTarget);
    Zako_SpawnType_80056BE4(0x1B, 0, arg0->slot);
    D_80140BC0_type07BackTargetOn = 1;
}
