#include "ctx.h"

typedef struct Entity {
    char pad[0x8F];
    u8 unk8F;
} Entity;

extern void func_80140A90(Entity *, int, int);
extern void Obj_PlaySE_80055424(Entity *, int);

void func_80140FD4(Entity *arg0) {
    u8 temp;

    temp = arg0->unk8F + 1;
    arg0->unk8F = temp;
    if (temp < 2) {
        func_80140A90(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
