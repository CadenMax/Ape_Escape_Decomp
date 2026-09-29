#include "ctx.h"

typedef struct EntityB {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} EntityB;

typedef struct Unk80141200 {
    char unk0[0xC];
} Unk80141200;

extern Unk80141200 D_80141200[];

extern void func_80070310(SVECTOR *, Unk80141200 *);
extern void func_800553EC(EntityB *, int);
extern void Obj_PlaySE_80055424(EntityB *, int);

void func_8013F9D4(EntityB *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->unk24;
    sp10.vy = arg0->unk28 - 0x64;
    sp10.vz = arg0->unk2C;
    func_80070310(&sp10, &D_80141200[0]);
    func_80070310(&sp10, &D_80141200[1]);
    func_800553EC(arg0, 0);
    Obj_PlaySE_80055424(arg0, 0x79);
}
