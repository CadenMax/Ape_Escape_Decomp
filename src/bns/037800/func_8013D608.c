#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0xAE - 0x8C];
    s16 unkAE;
} Entity;

extern void func_80051E54(Entity *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);

void func_8013D608(Entity *arg0) {
    arg0->unk80 = 7;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_80051E54(arg0);
    Obj_PlaySE_80055424(arg0, 0x9A);
    Obj_Countdown_800558AC(arg0, 0xC);
    arg0->unkAE = 0;
}
