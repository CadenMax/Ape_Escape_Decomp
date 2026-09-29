#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u8 unk26[0x6];
    u16 unk2C;
    u8 unk2E[0x6C];
    s16 unk9A;
    u8 unk9C[0x2];
    s16 unk9E;
    u8 unkA0[0x6];
    s16 unkA6;
    u8 unkA8[0x8];
    s16 unkB0;
} Entity;

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void func_8005698C(Entity *);
extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);

void func_80141504(Entity *arg0) {
    if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6) != 0) {
        func_8005698C(arg0);
        return;
    }
    Obj_TurnToward_8005687C(arg0, (s16) ((u16) arg0->unk9A - arg0->unk24), (s16) ((u16) arg0->unk9E - arg0->unk2C), 0, (s32) arg0->unkB0);
}
