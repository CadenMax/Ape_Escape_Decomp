#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0xB4 - 0x2E];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    s32 unkE0;
} Entity;

extern s32 func_8005830C(void *, s32);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013FC4C(Entity *arg0) {
    if (!(arg0->unkE0 & 1)) {
        if (func_8005830C(arg0, 0) == 6) {
            arg0->unkE0 |= 1;
            return;
        }
        arg0->unkB4 = func_80058240(arg0, 0xC8, arg0->unk24, (s16)(arg0->unk28 - 0xD7), arg0->unk2C, 0x401, 0x202);
    }
}
