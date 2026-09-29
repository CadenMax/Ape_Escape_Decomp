#include "ctx.h"

typedef struct Actor8013E {
    u8 pad00[0x24];
    s16 unk24;
    u8 pad26[0x28 - 0x26];
    s16 unk28;
    u8 pad2A[0x2C - 0x2A];
    s16 unk2C;
    u8 pad2E[0x82 - 0x2E];
    u8 unk82;
    u8 pad83[0xE0 - 0x83];
    u32 unkE0;
} Actor8013E;

extern void Effect_Spawn_80069918(s32, s16 *);
extern void func_80051EB8(Actor8013E *, s32);
extern void Obj_PlaySE_80055424(Actor8013E *, s32);
extern void func_80058240(Actor8013E *, s32, s32, s32, s32, s32, s32);

void func_8013E994(Actor8013E *arg0) {
    s16 sp[3];

    sp[0] = arg0->unk24;
    sp[1] = arg0->unk28;
    sp[2] = arg0->unk2C;
    Effect_Spawn_80069918(0x102, sp);
    func_80051EB8(arg0, 0);
    arg0->unk82 = 0;
    arg0->unkE0 = arg0->unkE0 & 0xFFEFFFFF;
    Obj_PlaySE_80055424(arg0, 0x6E);
    func_80058240(arg0, 0x12C, arg0->unk24, arg0->unk28, arg0->unk2C, 0x201, 0x202);
}
