#include "ctx.h"
#include "player.h"

typedef struct Struct80055D48 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[6];
    u16 unk2C;
    s8 pad2E[0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Struct80055D48;

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

extern Player D_800EC2A0_player;

extern void *func_800A3820(void *, s32, s32);
extern void func_80055544(Struct80055D48 *, Vec8 *, s32, s32);

void func_800555F8(Struct80055D48 *arg0, s32 arg1) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = D_800EC2A0_player.posX - arg0->unk24;
    sp18.unk4 = D_800EC2A0_player.posZ - arg0->unk2C;
    sp10 = sp18;
    func_80055544(arg0, &sp10, arg1, 0);
}
