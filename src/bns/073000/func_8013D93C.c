#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x24];
    u16 unk24;
    s32 unk28;
    u16 unk2C;
    u8 pad2E[0x6C];
    u16 unk9A;
    s16 unk9C;
    u16 unk9E;
    u8 padA0[0x10];
    s16 unkB0;
} Entity;

extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern void func_80056220(Entity *, s32);
extern void func_8013D85C(Entity *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013D93C(Entity *arg0) {
    Obj_TurnToward_8005687C(arg0, (s16)(arg0->unk9A - arg0->unk24), (s16)(arg0->unk9E - arg0->unk2C), 0, arg0->unkB0);
    func_80056220(arg0, 0x12);
    func_8013D85C(arg0, (arg0->unk9C - arg0->unk28) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(arg0);
}
