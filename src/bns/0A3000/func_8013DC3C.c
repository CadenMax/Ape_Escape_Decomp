#include "ctx.h"

typedef struct Entity {
    char unk0[0x74];
    SVECTOR *unk74;
} Entity;

extern void func_8006AC50(SVECTOR *, int, int);

void func_8013DC3C(Entity *arg0) {
    SVECTOR sp10;
    SVECTOR *p;

    p = arg0->unk74;
    sp10.vx = p->vx;
    sp10.vy = p->vy + 0xDC;
    sp10.vz = p->vz;
    func_8006AC50(&sp10, 2, 1);
}
