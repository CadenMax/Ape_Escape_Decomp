#include "ctx.h"

typedef struct Entity {
    char unk00[0x28];
    s16 unk28;
    char unk2A[0x80 - 0x2A];
    s8 unk80;
    char unk81[0x9A - 0x81];
    s16 unk9A;
    char unk9C[0x9E - 0x9C];
    s16 unk9E;
    char unkA0[0xA6 - 0xA0];
    s16 unkA6;
    char unkA8[0xAA - 0xA8];
    s16 unkAA;
} Entity;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80055738(Entity *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_80055BBC(Entity *, s32);
extern void func_8013F17C(Entity *);

void func_8013F19C(Entity *arg0) {
    s16 x;

    x = arg0->unk9A + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12);
    if (func_80055738(arg0, x, arg0->unk28,
                      (s16) (arg0->unk9E + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12)),
                      0x14) != 0) {
        arg0->unk80 = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    func_80055BBC(arg0, 8);
    func_8013F17C(arg0);
}
