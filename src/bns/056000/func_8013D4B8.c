#include "ctx.h"

typedef struct Entity {
    u8 pad[0x7F];
    u8 unk7F;
    u8 pad80[0x62];
    u16 unkE2;
} Entity;

extern void func_8013D2FC(Entity *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013D4B8(Entity *arg0) {
    if (!(arg0->unkE2 & 1)) {
        if (arg0->unk7F == 0x10) {
            func_8013D2FC(arg0, -5, 0);
        } else {
            func_8013D2FC(arg0, -0xA, 1);
        }
        Obj_ApplyVelocity_80055510(arg0);
    }
}
