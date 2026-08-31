#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern s32 func_80057114(s32, s32, s32);
extern void func_80055424(Entity *, s32);

void func_8013E9EC(Entity *arg0, s32 arg1) {
    if (func_80057114(arg0->unk24, arg0->unk2C, 0xA00) != 0) {
        func_80055424(arg0, arg1);
    }
}
