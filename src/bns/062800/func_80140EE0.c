#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x80];
    s8 unk80;
    u8 unk81[0x19];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
} Entity;

extern s32 func_8013D0C8(void);
extern s32 func_8013D118(void);
extern s32 Player_WithinXZ_80057114(s16 a, s16 b, s16 c);
extern void Obj_Countdown_800558AC(Entity *e, s32 v);
extern void func_80140530(Entity *e);
extern s32 D_80145D20;

void func_80140EE0(Entity *arg0) {
    if (func_8013D0C8() != 0) {
        if (func_8013D118() == 0) {
            if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) != 0) {
                arg0->unk80 = 0xB;
                Obj_Countdown_800558AC(arg0, 0x3C);
                func_80140530(arg0);
                D_80145D20 = 2;
            }
        }
    }
}
