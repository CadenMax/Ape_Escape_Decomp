#include "ctx.h"

typedef struct Entity {
    char pad0[0x74];
    SVECTOR *unk74;
    SVECTOR *unk78;
    char pad7C[3];
    u8 unk7F;
    char pad80[0x4B];
    s8 unkCB;
} Entity;

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_8013EF5C(SVECTOR *, SVECTOR *, s32, s32);

void func_8013F630(Entity *arg0) {
    SVECTOR sp10;
    SVECTOR *a = arg0->unk74;
    SVECTOR *b = arg0->unk78;

    sp10.vx = a->vx - b->vx;
    sp10.vy = a->vy - b->vy;
    sp10.vz = a->vz - b->vz;
    func_80030200(&sp10, &sp10);
    sp10.vx = sp10.vx / 64;
    sp10.vy = sp10.vy / 64;
    sp10.vz = sp10.vz / 64;
    if (arg0->unk7F == 5) {
        func_8013EF5C(a, &sp10, arg0->unkCB, 0);
    } else {
        func_8013EF5C(a, &sp10, arg0->unkCB, 1);
    }
}
