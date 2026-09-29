#include "ctx.h"

typedef struct Room {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} Room;

typedef struct Monkey {
    u8 pad0[0x79];
    u8 unk79;
    u8 pad7A[0xEC - 0x7A];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    s16 unkF2;
    u8 padF4[0x176 - 0xF4];
    s16 unk176[50];
    u8 pad1DA[0];
    u8 unk1DA[16];
} Monkey;

extern Monkey *D_800B4DC8_curMonkey;
extern Room *D_800B4DC0;

extern s32 func_8002FC40(s32);
extern void func_80038074(s32);
extern s32 func_8003388C(s32, s32);
extern void func_800350A0(s32);
extern void func_800355FC(void);
extern s32 func_800339AC(void);
extern s32 func_80037D8C(void);
extern void func_80035494(void);
extern s32 func_8003518C(void);
extern void func_80038934(void);
extern void func_8003AC74(s32);
extern u16 func_80032E50(void);

s32 func_80038ABC(s16 arg0, s16 arg1) {
    s32 lim;
    s16 i;
    s16 n;
    s16 best;
    s16 bi;
    s16 v;

    lim = func_8002FC40(0x2AA);
    func_80038074(D_800B4DC8_curMonkey->unkF2);
    if (D_800B4DC8_curMonkey->unk79 == 0) {
        for (i = 0; i < D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2].unkB; i++) {
            n = func_8003388C(D_800B4DC8_curMonkey->unkF2, i);
            if (n != D_800B4DC8_curMonkey->unkEC && D_800B4DC8_curMonkey->unk1DA[i] != 1) {
                goto pick1;
            }
        }
        goto fail;
    rand_pick:
        best = v;
        bi = n;
        goto decide;
    }
    if (func_800339AC() != 0) {
        lim = func_8002FC40((func_80037D8C() << 12) / 360);
    }
    func_80035494();
    if (arg0 == 0 && func_8003518C() == 0) {
        goto noexit;
    }
    func_8003AC74(D_800B4DC8_curMonkey->unkF2);
    best = 0x2000;
    bi = -1;
    for (i = 0; i < D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2].unkB; i++) {
        n = func_8003388C(D_800B4DC8_curMonkey->unkF2, i);
        if (n == D_800B4DC8_curMonkey->unkEC || D_800B4DC8_curMonkey->unk1DA[i] == 1) {
            continue;
        }
        v = D_800B4DC8_curMonkey->unk176[i];
        if (v < lim && func_80032E50() % 100 < 5) {
            goto rand_pick;
        }
        if (v < best) {
            best = v;
            bi = n;
        }
    }
decide:
    if (arg1 == 0 && !(best < lim)) {
        goto fail;
    }
    if (bi >= 0) {
        func_800350A0(bi);
        return 1;
    }
    if (D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2].unkB == 0) {
        return 0;
    }
    for (i = 0; i < D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2].unkB; i++) {
        n = func_8003388C(D_800B4DC8_curMonkey->unkF2, i);
        if (n != D_800B4DC8_curMonkey->unkEC && D_800B4DC8_curMonkey->unk1DA[i] != 1) {
            goto pick3;
        }
    }
fail:
    func_800355FC();
    return 0;
pick1:
    func_800350A0(n);
    return 1;
pick3:
    func_800350A0(n);
    return 1;
noexit:
    func_80038934();
    return 1;
}
