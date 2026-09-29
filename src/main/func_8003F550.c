#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkAnim;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u8 pad5E[0x78 - 0x5E];
    u8 unk78;
    u8 pad79[0x96 - 0x79];
    s16 unk96;
    u8 pad98[0xF2 - 0x98];
    u16 unkF2;
    u8 padF4[0x128 - 0xF4];
    u16 unk128;
    u8 pad12A[0x12C - 0x12A];
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    u8 pad148[0x16C - 0x148];
    UnkAnim *unk16C;
    u16 unk170;
    u16 unk172;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;

extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern s32 func_80033C20(void);
extern s32 func_80033A5C(void);
extern s32 Monkey_SelectNode_8003B094(s32, s32);
extern int func_80032EA4(void);
extern s32 func_80033240(s32 a);
extern s32 func_80033A0C(void);
extern void func_800378E0(void);
extern s32 func_80040D1C(s32);

s32 func_8003F550(void) {
    VECTOR sp10;
    u16 x;
    u8 c;

    x = D_800B4DC8_curMonkey->unk96;
    if (D_800B4DC8_curMonkey->unk96 < (s32) D_800B4DC8_curMonkey->unk128) {
        if (D_800B4DC8_curMonkey->unk78 != 0x1D) {
            if (D_800B4DC8_curMonkey->unk96 < (s32) (D_800B4DC8_curMonkey->unk128 >> 1)) {
                if (D_800B4DC8_curMonkey->unk5C < D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 + D_800B4DC8_curMonkey->unk172) {
                    D_800B4DC8_curMonkey->unk5C = D_800B4DC8_curMonkey->unk5C + 1;
                }
            } else if (D_800B4DC8_curMonkey->unk96 >= (s32) (D_800B4DC8_curMonkey->unk128 - (D_800B4DC8_curMonkey->unk170 >> 1))) {
                if (func_80033A5C() != 0) {
                    D_800B4DC8_curMonkey->unk5C = D_800B4DC8_curMonkey->unk5C + 1;
                }
            }
            D_800B4DC8_curMonkey->unk5C = (D_800B4DC8_curMonkey->unk5C < D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2)
                ? D_800B4DC8_curMonkey->unk5C
                : D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2;
            D_800B4DC8_curMonkey->unk24 = D_800B4DC8_curMonkey->unk12C + (D_800B4DC8_curMonkey->unk13C >> 12) * (s16) x;
            D_800B4DC8_curMonkey->unk2C = D_800B4DC8_curMonkey->unk134 + (D_800B4DC8_curMonkey->unk144 >> 12) * (s16) x;
            D_800B4DC8_curMonkey->unk28 =
                (func_80040D1C(1) < D_800B4DC8_curMonkey->unk130 + (D_800B4DC8_curMonkey->unk140 * (s16) x) / 4096 +
                                        ((s16) x * 300) * (s16) x / 100)
                    ? func_80040D1C(1)
                    : D_800B4DC8_curMonkey->unk130 + (D_800B4DC8_curMonkey->unk140 * (s16) x) / 4096 +
                          ((s16) x * 300) * (s16) x / 100;
        }
        D_800B4DC8_curMonkey->unk96 = D_800B4DC8_curMonkey->unk96 + 1;
    } else {
        func_80034F18(D_800B4DC8_curMonkey->unkF2, &sp10);
        if (D_800B4DC8_curMonkey->unk78 == 0x1D) {
            D_800B4DC8_curMonkey->unk24 = sp10.vx;
            D_800B4DC8_curMonkey->unk28 = sp10.vy;
            D_800B4DC8_curMonkey->unk2C = sp10.vz;
        }
        if (Monkey_SelectNode_8003B094(1, 0) != 0) {
            func_800378E0();
        } else if (func_80033A0C() == 0) {
            c = D_800B4DC8_curMonkey->unk78;
            if (c != 9 && c != 0x3D && c != 0x1A && c != 0x35 && func_80033C20() == 0) {
                func_80033240(0);
            }
        }
    }
}
