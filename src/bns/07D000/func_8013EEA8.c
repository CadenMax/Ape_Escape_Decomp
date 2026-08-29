#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    char pad26[0x28 - 0x26];
    s16 unk28;
    char pad2A[0x2C - 0x2A];
    s16 unk2C;
    char pad2E[0xB4 - 0x2E];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    s32 unkE0;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern s32 func_8005838C(Entity *, s16 *, s32, s32);

void func_8013EEA8(Entity *arg0) {
    s16 sp[3];

    if (!(arg0->unkE0 & 1)) {
        if (func_8005830C(arg0, 0) == 6) {
            arg0->unkE0 |= 1;
            return;
        }
        sp[0] = arg0->unk24;
        sp[1] = arg0->unk28 - 0x190;
        sp[2] = arg0->unk2C;
        arg0->unkB4 = func_8005838C(arg0, sp, 0x104, 0x201);
    }
}
