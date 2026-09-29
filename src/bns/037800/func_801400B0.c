#include "ctx.h"

typedef struct Entity {
    char pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x80 - 0x66];
    s8 unk80;
    char pad81[0x94 - 0x81];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA8 - 0x9A];
    u16 unkA8;
    s16 unkAA;
    u16 unkAC;
} Entity;

extern s32 func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80140044(Entity *);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_801400B0(Entity *e) {
    if (func_80056DE4(e, 0x50, 0, -10) != 0 || func_80140044(e) != 0) {
        e->unk80 = 3;
        e->unkAA = e->unkAC;
        return;
    }
    e->unk94 = (e->unk60 * ((s32)(s16)e->unkA8 >> 3)) >> 12;
    e->unk98 = (e->unk64 * ((s32)(s16)e->unkA8 >> 3)) >> 12;
    Obj_ApplyVelocity_80055510(e);
}
