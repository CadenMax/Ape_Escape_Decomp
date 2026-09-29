#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    s32 unk28;
    u16 unk2C;
    u16 unk2E;
    u8 unk30[0x6A];
    u16 unk9A;
    s16 unk9C;
    u16 unk9E;
    u8 unkA0[0x10];
    s16 unkB0;
} Entity;

extern void Obj_TurnToward_8005687C(Entity *, s32, s32, s32, s32);
extern void func_80056220(Entity *, s32);
extern void func_801405F8(Entity *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_801406D8(Entity *e) {
    Obj_TurnToward_8005687C(e, (s16)(e->unk9A - e->unk24), (s16)(e->unk9E - e->unk2C), 0, e->unkB0);
    func_80056220(e, 0x12);
    func_801405F8(e, (e->unk9C - e->unk28) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(e);
}
