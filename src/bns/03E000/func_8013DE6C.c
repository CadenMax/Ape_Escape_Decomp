#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Entity;

extern void func_800A3820(void *, s32, s32);
extern void func_80070310(Struct8 *, void *);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8005218C(Entity *);
extern void func_80051EB8(Entity *, s32);
extern u8 D_80141254[];

void func_8013DE6C(Entity *arg0) {
    Struct8 sp10;
    Struct8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = arg0->unk24;
    sp18.unk2 = arg0->unk28;
    sp18.unk4 = arg0->unk2C;
    sp10 = sp18;
    func_80070310(&sp10, D_80141254);
    Obj_PlaySE_80055424(arg0, 0x4D);
    func_8005218C(arg0);
    func_80051EB8(arg0, 1);
}
