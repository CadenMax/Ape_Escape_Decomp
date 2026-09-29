#include "ctx.h"

typedef struct Entity {
    char pad0[0x28];
    s16 unk28;
    char pad2A[0x80 - 0x2A];
    s8 unk80;
    char pad81[0x9A - 0x81];
    u16 unk9A;
    char pad9C[0x9E - 0x9C];
    u16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
    char padA8[0xAA - 0xA8];
    s16 unkAA;
} Entity;

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern s32 func_80055738(Entity *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_80055BBC(Entity *, s32);
extern void func_80056400(Entity *, s32);

void func_8013F1B0(Entity *arg0) {
    s16 x;

    x = arg0->unk9A + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12);
    if (func_80055738(arg0, x, arg0->unk28,
                      (s16) (arg0->unk9E + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12)),
                      0x14) != 0) {
        arg0->unk80 = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    func_80055BBC(arg0, 8);
    func_80056400(arg0, 0x14);
}
