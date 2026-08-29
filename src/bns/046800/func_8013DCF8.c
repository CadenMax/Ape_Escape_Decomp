#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x5C];
    u16 unk8C;
    char unk8E[0x2E];
    s16 unkBC;
    char unkBE[0x2];
    s16 unkC0;
} Entity;

extern void func_8013DAD8(Entity *);
extern s32 func_80055390(Entity *, s32);
extern void func_8013DB6C(Entity *);

s32 func_8013DCF8(Entity *arg0, s32 arg1) {
    s32 dx;
    s32 dz;
    s32 hit;
    s32 ret;

    ret = 0;
    if (arg0->unk8C != 0) {
        dx = arg0->unkBC - arg0->unk24;
        dz = arg0->unkC0 - arg0->unk2C;
        hit = ((dx * dx) + (dz * dz)) < (arg1 * arg1);
    } else {
        func_8013DAD8(arg0);
        hit = func_80055390(arg0, 0);
    }
    if (hit != 0) {
        func_8013DB6C(arg0);
        ret = 1;
    }
    return ret;
}
