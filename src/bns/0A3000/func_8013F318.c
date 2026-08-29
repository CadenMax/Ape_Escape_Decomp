#include "ctx.h"

typedef struct Entity {
    u8 pad[0x80];
    u8 unk80;
    u8 pad81[0xE];
    u8 unk8F;
} Entity;

extern s32 func_8013F2A4(Entity *arg0);
extern void func_8013F1F4(Entity *arg0, s32 arg1);

s32 func_8013F318(Entity *arg0) {
    if (func_8013F2A4(arg0) == -1) {
        return 0;
    }
    if (arg0->unk8F != 0) {
        arg0->unk80 = 6;
        func_8013F1F4(arg0, 9);
    } else {
        arg0->unk80 = 9;
        func_8013F1F4(arg0, 8);
    }
    arg0->unk8F ^= 1;
    return 1;
}
