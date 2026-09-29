#include "ctx.h"

typedef struct Actor {
    u8 pad00[0x24];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad30[0x80 - 0x30];
    u8 unk80;
    u8 pad81[0x8E - 0x81];
    u8 unk8E;
    u8 pad8F[0x90 - 0x8F];
    SVECTOR *target;
    u8 pad94[0xE0 - 0x94];
    s32 unkE0;
} Actor;

extern void func_80055544(Actor *, SVECTOR *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);

void func_80140150(Actor *self) {
    SVECTOR delta;
    SVECTOR *target;
    s16 dx;
    s16 dz;

    target = self->target;
    dx = target->vx - self->posX;
    delta.vx = dx;
    delta.vy = 0;
    dz = target->vz - self->posZ;
    delta.vz = dz;
    if (dz * 2 + dx * dx < 0x190) {
        self->unk8E = 1;
        self->unkE0 &= ~0x40;
        self->posX = target->vx;
        self->posZ = target->vz;
        self->unk80 = 1;
    } else {
        func_80055544(self, &delta, 0x14, 0x800);
        Obj_ApplyVelocity_80055510(self);
    }
}
