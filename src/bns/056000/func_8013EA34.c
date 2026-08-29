#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x64];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Entity;

extern s32 func_8013E9C8(Entity *arg0);
extern s32 func_8013E9F8(Entity *arg0);

void func_8013EA34(Entity *arg0) {
    if (func_8013E9C8(arg0) == 0) {
        if (func_8013E9F8(arg0) != 0) {
            arg0->unk98 = 0;
            arg0->unk94 = 0;
            arg0->unk24 = arg0->unk9A;
            arg0->unk2C = arg0->unk9E;
        }
    }
}
