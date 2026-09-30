#include "ctx.h"
#include "zako.h"

typedef struct Obj80140B80 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x20 - 0x0C];
    s16 unk20;
    s16 unk22;
} Obj80140B80;

extern Obj80140B80 D_80140B80_type07BackCollider;
extern SVECTOR D_80140BB8_type07BackTarget;
extern u8 D_800E78A5_zakoAreaDisp;
extern void Zako_DebugDrawBox_800590EC(Obj80140B80 *, s32, s32);

void ZakoAI_Type07_UpdateBackTarget_8013D918(Zako *z) {
    u32 flags;
    SVECTOR *a;
    SVECTOR *b;

    flags = z->flags.w;
    a = (SVECTOR *)z->attach0;
    b = (SVECTOR *)z->attach1;
    if ((flags >> 2) & 1) {
        z->flags.w = flags & ~0x2000;
        a->vx = z->posX;
        a->vz = z->posZ;
        b->vx = z->posX;
        b->vz = z->posZ;
    } else {
        z->flags.w = flags | 0x2000;
    }

    D_80140BB8_type07BackTarget.vx = (a->vx + b->vx) / 2;
    D_80140B80_type07BackCollider.x = D_80140BB8_type07BackTarget.vx;
    D_80140BB8_type07BackTarget.vy = (a->vy + b->vy) / 2;
    D_80140B80_type07BackCollider.y = D_80140BB8_type07BackTarget.vy;
    D_80140BB8_type07BackTarget.vz = (a->vz + b->vz) / 2;
    D_80140B80_type07BackCollider.unk20 = 0x96;
    D_80140B80_type07BackCollider.unk22 = 0x12C;
    D_80140B80_type07BackCollider.z = D_80140BB8_type07BackTarget.vz;

    if (D_800E78A5_zakoAreaDisp >= 2) {
        Zako_DebugDrawBox_800590EC(&D_80140B80_type07BackCollider, 0x96, 0x12C);
    }
}
