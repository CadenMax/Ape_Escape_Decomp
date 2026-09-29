#include "ctx.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0xC];
    s16 unk10;
    u8 pad12[6];
} UnkB4DC0;

typedef struct Monkey2 {
    u8 pad0[0x79];
    u8 unk79;
    u8 unk7A;
    u8 pad7B[0x96 - 0x7B];
    s16 unk96;
    u8 pad98[0xF4 - 0x98];
    u16 unkF4;
    u8 padF6[0x126 - 0xF6];
    u16 unk126;
    s16 unk128;
    u8 pad12A[0x20C - 0x12A];
    s32 unk20C;
    u8 pad210[0x22C - 0x210];
    s16 unk22C;
    u8 pad22E[0x248 - 0x22E];
    u32 unk248;
    u32 unk24C;
} Monkey;

extern UnkB4DC0 *D_800B4DC0;
extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_QueueVoice_80033764(s32, s32);
extern void func_80052CC0(s16, s32);
extern void func_8005B8A0(s32, s16, s32);
extern void func_80034B94(s16, s16 *, s16 *, s16 *);
extern void func_80033240(s32);
extern void func_80035938(s16);
extern s32 func_80033A0C(void);
extern s32 func_80039304(Monkey *);
extern void func_80036404(void);
extern s32 func_80052C6C(s16);

s32 func_80040DB0(s16 arg0) {
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s16 ret;
    Monkey *m;
    Monkey *m2;
    u16 t;
    u8 save;
    u16 cur;

    ret = 0;
    m = D_800B4DC8_curMonkey;
    if (m->unk7A != 4) {
        return 0;
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x20) {
        m->unk248 |= 0x04000000;
    } else {
        m->unk248 &= ~0x04000000;
    }
    m2 = D_800B4DC8_curMonkey;
    m2->unk248 &= ~0x00400000;
    if (m2->unk79 == 1 && (D_800B4DC0[(s16)arg0].unk0 & 0x1000)) {
        m2->unk96 = 0;
        m2->unk128 = 0x1E;
        m2->unk24C |= 1;
        Monkey_QueueVoice_80033764(0x27, 0);
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x4000) {
        func_80052CC0(D_800B4DC0[(s16)arg0].unk10, 1);
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x800) {
        func_8005B8A0(0, D_800B4DC0[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x20000) {
        func_8005B8A0(1, D_800B4DC0[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x40000) {
        func_8005B8A0(2, D_800B4DC0[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 0x400) {
        func_80034B94(arg0, &sp10, &sp12, &sp14);
        func_80033240(0x29);
        ret = 1;
    }
    if (D_800B4DC8_curMonkey->unk79 == 0 && (D_800B4DC0[(s16)arg0].unk0 & 0x80000)) {
        func_80035938(arg0);
        ret = 1;
    }
    if (D_800B4DC0[(s16)arg0].unk0 & 4) {
        t = D_800B4DC0[(s16)arg0].unk10;
        save = D_800B4DC8_curMonkey->unk79;
        if (D_800B4DC0[(s16)arg0].unk10 < 0) {
            t = 0;
        }
        D_800B4DC8_curMonkey->unk22C = t;
        D_800B4DC8_curMonkey->unk248 |= 0x400000;
        func_80033240(0x42);
        ret = 1;
        D_800B4DC8_curMonkey->unk79 = save;
    } else {
        if (D_800B4DC0[(s16)arg0].unk0 & 8) {
            if (func_80033A0C()) {
                cur = D_800B4DC8_curMonkey->unk126;
                if (cur == func_80039304(D_800B4DC8_curMonkey)) {
                    func_80033240(0x26);
                } else {
                    func_80033240(0x16);
                }
                ret = 1;
                D_800B4DC8_curMonkey->unk248 |= 0x400000;
                D_800B4DC8_curMonkey->unk79 = 0;
                goto end;
            }
            if ((D_800B4DC0[(s16)arg0].unk0 & 8) && D_800B4DC0[(s16)arg0].unk10 < D_800B4DC8_curMonkey->unk20C) {
                func_80036404();
                ret = 1;
                D_800B4DC8_curMonkey->unk248 |= 0x400000;
                D_800B4DC8_curMonkey->unk79 = 0;
                goto end;
            }
        }
        if ((D_800B4DC0[(s16)arg0].unk0 & 0x8000) && D_800B4DC8_curMonkey->unk20C < 0x5DC) {
            D_800B4DC8_curMonkey->unk248 |= 0x400000;
            func_80033240(0x42);
            ret = 1;
            D_800B4DC8_curMonkey->unk79 = 0;
        } else if (D_800B4DC0[(s16)arg0].unk0 & 0x10000) {
            if (func_80052C6C(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10 / 100) != 2) {
                D_800B4DC8_curMonkey->unk248 |= 0x400000;
                func_80033240(0);
                ret = 1;
                D_800B4DC8_curMonkey->unk79 = 0;
            }
        }
    }
end:
    if (ret) {
        D_800B4DC8_curMonkey->unk248 |= 0x100000;
    }
    return ret;
}
