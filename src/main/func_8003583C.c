#include "ctx.h"

typedef struct UnkB4DC8 {
    u8 pad0[0x4A];
    s16 unk4A;
    u8 pad4C[0x78 - 0x4C];
    u8 unk78;
    u8 pad79[0x7C - 0x79];
    u8 unk7C;
    u8 pad7D[0x8E - 0x7D];
    s16 unk8E;
    u8 pad90[0xF2 - 0x90];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x15C - 0xF6];
    s32 unk15C;
    u8 pad160[0x230 - 0x160];
    s32 unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23C;
    s16 unk240;
    u8 pad242[0x248 - 0x242];
    s32 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern void func_80038F20(s32);
extern s32 func_80033240(s32 a);
extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern void func_8003B8A0(s16, s16, s16 *, UnkB4DC8 *);
extern s32 Sound_StartLoop_8008839C(s32, s32, s32);

s32 func_8003583C(void) {
    VECTOR sp10;
    s16 sp20[4];
    s32 prev;
    s32 temp;
    s16 angle;

    prev = D_800B4DC8_curMonkey->unk78;
    func_80033240(0x1E);

    D_800B4DC8_curMonkey->unk8E = 0x3E8;
    D_800B4DC8_curMonkey->unk230 = 0;
    D_800B4DC8_curMonkey->unk248 |= 0x80000000;
    D_800B4DC8_curMonkey->unk4A = -0x4000;
    D_800B4DC8_curMonkey->unk248 &= 0xFEFFFFFF;
    func_8003B8A0(D_800B4DC8_curMonkey->unkF4, D_800B4DC8_curMonkey->unkF2, sp20, D_800B4DC8_curMonkey);

    func_80034F18(D_800B4DC8_curMonkey->unkF2, &sp10);
    D_800B4DC8_curMonkey->unk234 = sp10.vx;
    D_800B4DC8_curMonkey->unk238 = sp10.vy;
    angle = sp20[0];
    temp = sp10.vz;
    D_800B4DC8_curMonkey->unk240 = angle;
    D_800B4DC8_curMonkey->unk23C = temp;
    func_80038F20(temp);

    if ((prev == 0x1E) || (prev == 0x20)) {
        return 1;
    }
    D_800B4DC8_curMonkey->unk15C = Sound_StartLoop_8008839C(1, 0x6050, D_800B4DC8_curMonkey->unk7C);
    return 1;
}
