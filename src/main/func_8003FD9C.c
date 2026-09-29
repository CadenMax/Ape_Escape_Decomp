#include "ctx.h"

typedef struct Unk16CEntry {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk16CEntry;

typedef struct Player {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    u16 unk5C;
    char pad5E[0x78 - 0x5E];
    u8 unk78;
    char pad79[0x96 - 0x79];
    s16 unk96;
    char pad98[0x128 - 0x98];
    u16 unk128;
    char pad12A[0x130 - 0x12A];
    s32 unk130;
    char pad134[0x140 - 0x134];
    s32 unk140;
    char pad144[0x16C - 0x144];
    Unk16CEntry *unk16C;
    u16 unk170;
    u16 unk172;
} Player;

extern Player *D_800B4DC8_curMonkey;

extern s32 func_80033240(s32 a);
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern int func_80032EA4(void);
extern s32 func_80033A0C(void);
extern s32 func_80033C20(void);
extern s32 func_80033A5C(void);
extern s32 Monkey_SelectNode_8003B094(s32, s32);
extern void func_800378E0(void);

void func_8003FD9C(void) {
    s16 t;
    u16 x;
    u8 c;

    t = D_800B4DC8_curMonkey->unk96;
    x = D_800B4DC8_curMonkey->unk96;
    if (t < D_800B4DC8_curMonkey->unk128) {
        if (D_800B4DC8_curMonkey->unk78 != 0x1D) {
            if (t < (D_800B4DC8_curMonkey->unk128 >> 1)) {
                if (D_800B4DC8_curMonkey->unk5C < D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 + D_800B4DC8_curMonkey->unk172) {
                    D_800B4DC8_curMonkey->unk5C = D_800B4DC8_curMonkey->unk5C + 1;
                }
            } else if (t >= (s32) (D_800B4DC8_curMonkey->unk128 - (D_800B4DC8_curMonkey->unk170 >> 1))) {
                if (func_80033A5C() != 0) {
                    D_800B4DC8_curMonkey->unk5C = D_800B4DC8_curMonkey->unk5C + 1;
                }
            }
            D_800B4DC8_curMonkey->unk5C = (D_800B4DC8_curMonkey->unk5C < D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2)
                ? D_800B4DC8_curMonkey->unk5C
                : D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2;
            D_800B4DC8_curMonkey->unk28 =
                (func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C) <
                 D_800B4DC8_curMonkey->unk130 - D_800B4DC8_curMonkey->unk140 * (s16) x + ((s16) x * 400) * (s16) x / 100)
                    ? func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C)
                    : D_800B4DC8_curMonkey->unk130 - D_800B4DC8_curMonkey->unk140 * (s16) x + ((s16) x * 400) * (s16) x / 100;
        }
        D_800B4DC8_curMonkey->unk96 = D_800B4DC8_curMonkey->unk96 + 1;
    } else if (Monkey_SelectNode_8003B094(1, 0) != 0) {
        func_800378E0();
    } else if (func_80033A0C() == 0) {
        c = D_800B4DC8_curMonkey->unk78;
        if (c != 9 && c != 0x3D && c != 0x1A && c != 0x35 && func_80033C20() == 0) {
            func_80033240(0);
        }
    }
}
