#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x28];
    s16 unk28;
    u8 unk2A[0x80 - 0x2A];
    u8 unk80;
    u8 unk81[0x9A - 0x81];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 unkA0[6];
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
} Entity;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80055738(Entity *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_80055BBC(Entity *, s32);
extern void func_8013DD60(Entity *);

void func_8013DD80(Entity *arg0) {
    s16 x;
    s16 y;

    x = arg0->unk9A + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12);
    y = arg0->unk9E + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12);
    if (func_80055738(arg0, x, arg0->unk28, y, 0x14) != 0) {
        arg0->unk80 = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    func_80055BBC(arg0, 8);
    func_8013DD60(arg0);
}
