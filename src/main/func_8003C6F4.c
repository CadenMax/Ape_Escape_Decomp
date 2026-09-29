#include "ctx.h"

typedef union Unk248 {
    u32 w;
    u8 b[4];
} Unk248;

typedef struct Unk16C {
    u16 unk0;
    u16 unk2;
    s32 unk4;
} Unk16C;

typedef struct UnkB4DB0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x82];
} UnkB4DB0;

typedef struct UnkB4DC8 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
    u8 pad5E[0x2];
    s16 unk60[0x8];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[0x2];
    u8 unk78;
    u8 pad79[0x3];
    u8 unk7C;
    u8 pad7D[0x17];
    s16 unk94;
    u8 pad96[0x6];
    s16 unk9C[0x42];
    s16 unk120;
    u8 pad122[0x4A];
    Unk16C *unk16C;
    u8 pad170[0x9C];
    s32 unk20C;
    u8 pad210[0x18];
    u32 unk228;
    u8 pad22C[0x1C];
    Unk248 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DB0 *D_800B4DB0;
extern u32 D_800AEC40;

extern s32 func_80032EA4(void);
extern void func_80038F20(void);
extern s32 func_80033240(s32);
extern s32 func_80033A0C(void);
extern s32 func_80033C20(void);
extern s32 func_80033A5C(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void func_80037570(void);
extern void func_80037928(void);
extern s32 func_800405E4(s32);
extern s32 func_800339AC(void);
extern s32 func_8003518C(void);
extern void func_8003C224(void);
extern void func_8003C588(void);
extern s32 func_80033C00(void);
extern s32 func_80036CF0(void);
extern s16 func_80037440(void);
extern void func_800342BC(s16);
extern s32 func_80033020(void);
extern void func_800300D0(s16 *, s16 *, s16 *);

void func_8003C6F4(void) {
    UnkB4DC8 *p;
    s16 tmp;
    u8 c;
    s32 prev;

    c = D_800B4DC8_curMonkey->unk78;
    if (c == 3 || c == 8) {
        func_80038F20();
    }
    c = D_800B4DC8_curMonkey->unk78;
    if (((c == 0x24 || c == 8) &&
         D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 == D_800B4DC8_curMonkey->unk5C - 10) ||
        ((c = D_800B4DC8_curMonkey->unk78, c == 0x1A || c == 0x35) &&
         D_800AEC40 % 300 != 0)) {
        if ((s16)func_800405E4(0) != 0) {
            D_800B4DC8_curMonkey->unk248.b[1] = 0;
        } else {
            D_800B4DC8_curMonkey->unk248.b[1]++;
        }
    }
    if (func_8003518C() != 0) {
        if (Monkey_SelectNode_8003B094(1, 1) != 0) {
            prev = D_800B4DC8_curMonkey->unk78;
            func_80037570();
            if (D_800B4DC8_curMonkey->unk78 != 9 && func_80033C00() == 0) {
                func_8003C224();
            }
            if (D_800B4DC8_curMonkey->unk78 != prev) {
                return;
            }
        } else {
            if (func_80033A0C() == 0 && D_800B4DC8_curMonkey->unk78 != 9 &&
                func_80033C00() == 0) {
                c = D_800B4DC8_curMonkey->unk78;
                if (c != 0x3D && c != 0x1A && c != 0x35 &&
                    func_80033C20() == 0 && D_800B4DC8_curMonkey->unk20C >= 200) {
                    func_80033240(0);
                    return;
                }
            }
            Monkey_SelectNode_8003B094(0, 0);
            func_80036CF0();
            if (D_800B4DC8_curMonkey->unk78 != 9 && func_80033C00() == 0) {
                func_8003C224();
            }
        }
    }
    if (func_80033A5C() != 0) {
        if (D_800AEC40 % 5 == 0 && func_800405E4(1) != 0) {
            Monkey_SelectNode_8003B094(0, 0);
            goto check;
        }
        if ((D_800B4DC8_curMonkey->unk5C - D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) % 5 == 0 &&
            ((D_800B4DC8_curMonkey->unk248.w >> 23) & 1) && D_800B4DC8_curMonkey->unk78 == 8) {
            tmp = func_80037440();
            if (tmp != 100) {
                func_800342BC(tmp);
            }
        }
        if (func_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->unk120 > 0) {
                func_8003C588();
            }
        } else {
            p = D_800B4DC8_curMonkey;
            if (p->unk94 > 0 && D_800B4DB0[p->unk7C].unk4 != 0) {
                func_800300D0(p->unk9C, p->unk60, p->unk60);
                D_800B4DC8_curMonkey->unk94--;
            }
        }
        if (D_800B4DC8_curMonkey->unk228 & 2) {
            D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72;
        }
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
        return;
    }
    if (func_800405E4(0) != 0) {
        Monkey_SelectNode_8003B094(0, 0);
        func_80037570();
check:
        if (D_800B4DC8_curMonkey->unk78 != 9 && func_80033C00() == 0) {
            func_8003C224();
        }
    } else if ((func_800339AC() == 0 &&
                D_800B4DC8_curMonkey->unk248.b[1] >= func_80033020()) ||
               (func_800339AC() != 0 && D_800B4DC8_curMonkey->unk248.b[1] != 0)) {
        D_800B4DC8_curMonkey->unk248.b[1] = 0;
        func_80037928();
    } else {
        func_80037570();
    }
}
