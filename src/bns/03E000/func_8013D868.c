#include "ctx.h"

typedef struct Entity {
    char pad[0x24];
    s16 unk24;
    s16 pad26;
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, int);
extern void func_80070310(SVECTOR *, void *);
extern void func_8005218C(Entity *);
extern void func_80051EB8(Entity *, int);
extern u8 D_80141248[];

void func_8013D868(Entity *arg0) {
    SVECTOR sp10;

    Obj_PlaySE_80055424(arg0, 0x4D);
    sp10.vx = arg0->unk24;
    sp10.vy = arg0->unk28;
    sp10.vz = arg0->unk2C;
    func_80070310(&sp10, D_80141248);
    func_8005218C(arg0);
    func_80051EB8(arg0, 1);
}
