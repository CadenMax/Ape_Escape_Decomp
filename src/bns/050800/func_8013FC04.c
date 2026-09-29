#include "ctx.h"

typedef struct Entity {
    char pad[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Entity;

extern int func_80055738(Entity *, s16, s16, s16, int);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013FC04(Entity *arg0) {
    if (func_80055738(arg0, arg0->unk9A, arg0->unk9C, arg0->unk9E, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
}
