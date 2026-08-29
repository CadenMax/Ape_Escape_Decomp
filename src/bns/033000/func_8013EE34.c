#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity {
    u8 unk00[0x78];
    Vec3s *unk78;
} Entity;

extern void func_8006AC50(Vec3s *, s32, s32);

void func_8013EE34(Entity *arg0) {
    Vec3s sp10;
    Vec3s *p;

    p = arg0->unk78;
    sp10.x = p->x;
    sp10.y = p->y + 0xDC;
    sp10.z = p->z;
    func_8006AC50(&sp10, 2, 0);
}
