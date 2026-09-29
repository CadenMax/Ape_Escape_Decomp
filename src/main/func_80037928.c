#include "ctx.h"

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 unk79;
    u8 pad7A[2];
    u8 unk7C;
    u8 pad7D[0x17];
    s16 unk94;
    u8 pad96[0x56];
    s16 unkEC;
    u8 padEE[0x11E];
    s32 unk20C;
    u8 pad210[0x12];
    s8 unk222;
    u8 pad223[5];
    u32 unk228;
    u8 pad22C[0x1C];
    u32 unk248;
} UnkB4DC8;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[0x74];
} UnkB4DB0;

typedef struct {
    s32 unk0;
    u32 unk4;
} UnkAEA20;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DB0 *D_800B4DB0;
extern UnkAEA20 D_800AEA20_monkeyActionInfo[];

extern void func_800331D0(void);
extern s32 func_80033240(s32 a);
extern s32 func_80033C20(void);
extern void func_80037570(void);
extern u16 func_80032E50(void);
extern s32 func_80033A0C(void);
extern s32 func_80033BBC(void);
extern s32 func_80033C54(void);
extern s32 func_80036CF0(void);
extern void func_80036320(void);
extern void func_8003643C(void);
extern void func_80039268(void);

void func_80037928(void) {
    UnkB4DC8 *p;
    u16 rnd;
    u8 flag;
    u8 cond;
    u8 c;

    cond = D_800B4DC8_curMonkey->unk79 == 1;
    c = D_800B4DC8_curMonkey->unk78;
    flag = 0;
    if (c == 0xC || c == 0x24) {
        flag = 1;
    }
    if ((D_800B4DC8_curMonkey->unk248 >> 20) & 1) {
        return;
    }
    if (func_80033A0C() != 0) {
        func_80037570();
        return;
    }
    D_800B4DC8_curMonkey->unk79 = 0;
    p = D_800B4DC8_curMonkey;
    if (((D_800AEA20_monkeyActionInfo[p->unk78].unk4 >> 3) & 1) && p->unk222 > 0) {
        func_800331D0();
    } else if (func_80036CF0() == 0) {
        p = D_800B4DC8_curMonkey;
        if (D_800B4DB0[p->unk7C].unk2 == 0 && D_800B4DB0[p->unk7C].unk4 == 0) {
            if (D_800B4DB0[p->unk7C].unk12 < p->unk20C &&
                (u16)(func_80032E50() % 100) >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk8) {
                func_80033240(0);
            } else {
                func_80036320();
            }
        } else if (D_800B4DC8_curMonkey->unk94 > 0) {
            func_80033240(2);
        } else {
            c = D_800B4DC8_curMonkey->unk78;
            if (c == 0x19) {
                func_80033240(0x18);
            } else if ((c == 2 || func_80033BBC() != 0) &&
                       (u16)(func_80032E50() % 100) < D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk8) {
                func_80036320();
            } else if (D_800B4DC8_curMonkey->unk78 == 2 &&
                       (u16)(func_80032E50() % 100) < 10) {
                if ((func_80032E50() & 1) == 0) {
                    func_80033240(0x27);
                } else {
                    func_80033240(0x28);
                }
            } else if (cond != 0) {
                if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unkE < D_800B4DC8_curMonkey->unk20C) {
                    func_80033240(0x18);
                } else {
                    func_80033240(0x19);
                }
            } else {
                rnd = func_80032E50() % 100;
                if (rnd < 9) {
                    func_8003643C();
                } else {
                    func_80033240(2);
                }
            }
        }
    }
    if (func_80033C54() == 0) {
        c = D_800B4DC8_curMonkey->unk78;
        if (c != 9 && c != 0x1A && c != 0x35 && !(D_800B4DC8_curMonkey->unk228 & 0x200) &&
            func_80033A0C() == 0) {
            D_800B4DC8_curMonkey->unkEC = -1;
        }
    }
    if (flag != 0 && func_80033C20() == 0) {
        func_80039268();
    }
}
