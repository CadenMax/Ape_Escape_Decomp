#include "ctx.h"

typedef struct Entity {
    u8 pad[0xA8];
    u16 unkA8;
    u8 pad2[0xE2 - 0xAA];
    u16 unkE2;
} Entity;

extern void func_80056DE4(Entity *, s32, s32, s32);
extern void func_80055738(Entity *, s16, s16, s16, s32);
extern s32 func_80055390(Entity *, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013FB54(Entity *arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (arg0->unkE2 & 1) {
        func_80056DE4(arg0, 0x1E, 0x14, 0);
    }
    func_80055738(arg0, arg1, arg2, arg3, (s32) ((s32) (arg0->unkA8 << 16) >> 19));
    if (func_80055390(arg0, 0) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
}
