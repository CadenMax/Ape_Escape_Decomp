#include "ctx.h"

typedef struct Entity {
    char unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    char unk22[0xB4 - 0x22];
    s32 unkB4;
    char unkB8[0xDD - 0xB8];
    u8 unkDD;
} Entity;

extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013F6DC(Entity *arg0) {
    s32 var_a0;

    var_a0 = 0;
    if (arg0->unkDD != 0) {
        var_a0 = 0xA00;
    }
    arg0->unkB4 = func_80058240(arg0, 0xC8, arg0->unk1C, arg0->unk1E, arg0->unk20, var_a0 | 1, 0x201);
}
