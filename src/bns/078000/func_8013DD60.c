#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity {
    char pad0[0x74];
    Vec3s *unk74;
} Entity;

extern void func_8006AC50(Vec3s *, s32, s32);

void func_8013DD60(Entity *arg0) {
    Vec3s sp10;
    Vec3s *temp;

    temp = arg0->unk74;
    sp10.x = temp->x;
    sp10.y = temp->y + 0xDC;
    sp10.z = temp->z;
    func_8006AC50(&sp10, 2, 1);
}
