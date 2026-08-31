#include "ctx.h"

typedef struct UnkSub {
    u8 pad0[0x10];
    u16 unk10;
} UnkSub;

typedef struct Entity {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x7];
    UnkSub *unk88;
} Entity;

extern s32 func_8005656C(Entity *, s32, s32, s32, s32);
extern s32 func_800567D8(Entity *, s32, s32, s32);

s32 func_8013DBF4(Entity *arg0) {
    if ((func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x300) == 0) ||
        (func_800567D8(arg0, 0x5A, 0xB50, 0x600) != 0)) {
        arg0->unk80 = 3;
        arg0->unk7F = 4;
        arg0->unk5C = arg0->unk88->unk10;
        return 1;
    }
    return 0;
}
