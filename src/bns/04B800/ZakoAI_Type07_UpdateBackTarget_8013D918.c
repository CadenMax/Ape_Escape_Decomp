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
extern u8 D_800E78A5;
extern void Zako_DebugDrawBox_800590EC(Obj80140B80 *, s32, s32);

void ZakoAI_Type07_UpdateBackTarget_8013D918(Zako *arg0) {
    u32 flags;
    SVECTOR *a;
    SVECTOR *b;

    flags = arg0->flags.w;
    a = (SVECTOR *)arg0->attach0;
    b = (SVECTOR *)arg0->attach1;
    if ((flags >> 2) & 1) {
        arg0->flags.w = flags & ~0x2000;
        a->vx = arg0->posX;
        a->vz = arg0->posZ;
        b->vx = arg0->posX;
        b->vz = arg0->posZ;
    } else {
        arg0->flags.w = flags | 0x2000;
    }

    D_80140BB8_type07BackTarget.vx = (a->vx + b->vx) / 2;
    D_80140B80_type07BackCollider.x = D_80140BB8_type07BackTarget.vx;
    D_80140BB8_type07BackTarget.vy = (a->vy + b->vy) / 2;
    D_80140B80_type07BackCollider.y = D_80140BB8_type07BackTarget.vy;
    D_80140BB8_type07BackTarget.vz = (a->vz + b->vz) / 2;
    D_80140B80_type07BackCollider.unk20 = 0x96;
    D_80140B80_type07BackCollider.unk22 = 0x12C;
    D_80140B80_type07BackCollider.z = D_80140BB8_type07BackTarget.vz;

    if (D_800E78A5 >= 2) {
        Zako_DebugDrawBox_800590EC(&D_80140B80_type07BackCollider, 0x96, 0x12C);
    }
}
