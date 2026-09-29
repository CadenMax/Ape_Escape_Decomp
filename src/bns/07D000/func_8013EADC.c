#include "ctx.h"

typedef struct Actor {
    u8 pad0[0x24];
    s16 x;
    s16 unk26;
    s16 y;
    s16 unk2A;
    s16 z;
    u8 pad2E[0x5E - 0x2E];
    s16 unk5E;
    u8 pad60[0x80 - 0x60];
    s8 unk80;
    u8 pad81[0xC8 - 0x81];
    s8 unkC8;
} Actor;

extern u8 D_80141AF8[];

extern void func_80070310(SVECTOR *, u8 *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8006B450(s16, s16, s16);
extern void Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E388(Actor *);
extern void func_8005218C(Actor *);
extern void func_80051E54(Actor *);

void func_8013EADC(Actor *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->x;
    sp10.vy = arg0->y;
    sp10.vz = arg0->z;
    func_80070310(&sp10, D_80141AF8);
    func_80070310(&sp10, &D_80141AF8[0xC]);
    Obj_PlaySE_80055424(arg0, 0x4D);
    func_8006B450(arg0->x, arg0->y, arg0->z);
    arg0->unk80 = 0x15;
    arg0->unkC8 = 0;
    arg0->unk5E = 1;
    Obj_Countdown_800558AC(arg0, 0x3C);
    func_8013E388(arg0);
    func_8005218C(arg0);
    func_80051E54(arg0);
}
