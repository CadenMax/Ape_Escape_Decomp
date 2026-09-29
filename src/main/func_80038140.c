#include "ctx.h"

typedef struct UnkB4DC0 {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0x8];
    u8 unk14[4];
} UnkB4DC0;

typedef struct Monkey {
    u8 pad0[0x24];
    s16 unk24;
    s16 pad26;
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
    u8 pad2E[0x78 - 0x2E];
    u8 unk78;
    u8 unk79;
    u8 pad7A;
    u8 unk7B;
    u8 pad7C[0xEC - 0x7C];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2;
    u8 padF4[0x176 - 0xF4];
    s16 unk176[50];
    u8 unk1DA[0x248 - 0x1DA];
    u32 unk248;
} Monkey;

extern UnkB4DC0 *D_800B4DC0;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey *D_800B4DB8;

extern s32 func_80033A0C(void);
extern u16 func_80032E50(void);
extern s32 func_8003388C(s16, s16);
extern s32 func_80032F44(void);
extern s32 func_800339AC(void);
extern s32 func_80037D8C(void);
extern s32 func_80037E0C(void);
extern s32 func_8002FC40(s32);
extern s32 func_80033C20(void);
extern void func_80038074(s16);

s32 func_80038140(s32 arg0) {
    s16 list[52];
    SVECTOR vec;
    s32 speed;
    s32 a;
    s32 i;
    s16 cnt;
    s16 best;
    s16 bestIdx;
    s16 bestId;
    s16 id;
    s16 own;
    s32 v;

    if (func_80033A0C()) {
        return func_8003388C(D_800B4DC8_curMonkey->unkF2, func_80032E50() % D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unkB);
    }
    if (func_80032F44() != 0) {
        speed = func_8002FC40(0);
    } else if (func_800339AC()) {
        speed = func_8002FC40(func_80037D8C());
    } else if ((D_800B4DC8_curMonkey->unk248 >> 26) & 1) {
        speed = func_8002FC40(0x38);
    } else {
        speed = func_8002FC40(func_80037E0C());
    }
    if (func_80033C20()) {
        speed <<= 1;
    }
    vec.vx = D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24;
    vec.vy = D_800B4DB8->unk28 - D_800B4DC8_curMonkey->unk28;
    vec.vz = D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C;
    best = -10000;
    bestIdx = -1;
    func_80038074(D_800B4DC8_curMonkey->unkF2);
    cnt = 0;
    for (i = 0; i < D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unkB; i++) {
        id = func_8003388C(D_800B4DC8_curMonkey->unkF2, i);
        if (id != D_800B4DC8_curMonkey->unkEC && D_800B4DC8_curMonkey->unk1DA[i] == 0) {
            list[cnt++] = id;
            if (D_800B4DC0[id].unk14[D_800B4DC8_curMonkey->unk7B] > best) {
                best = D_800B4DC0[id].unk14[D_800B4DC8_curMonkey->unk7B];
                bestIdx = i;
                bestId = id;
            }
        }
    }
    own = D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk14[D_800B4DC8_curMonkey->unk7B];
    if (best == 0 && own == 0) {
        if ((D_800B4DC8_curMonkey->unk248 >> 27) & 1) {
            D_800B4DC8_curMonkey->unk248 &= ~0x08000000;
        }
        return -1;
    }
    if (own < best || (s16)arg0 != 0) {
        if (bestIdx >= 0) {
            if (D_800B4DC8_curMonkey->unk79 == 0 || func_80033A0C() != 0 || D_800B4DC8_curMonkey->unk78 == 0x3D ||
                D_800B4DC8_curMonkey->unk176[bestIdx] < speed) {
                return bestId;
            }
        }
        for (i = 0; i < D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unkB; i++) {
            id = func_8003388C(D_800B4DC8_curMonkey->unkF2, i);
            if (id != D_800B4DC8_curMonkey->unkEC && D_800B4DC8_curMonkey->unk1DA[i] == 0) {
                v = D_800B4DC0[id].unk14[D_800B4DC8_curMonkey->unk7B];
                if (own < v || (best == 0 && own == 0 && v == 0)) {
                    if (D_800B4DC8_curMonkey->unk79 == 0 || D_800B4DC8_curMonkey->unk176[i] < speed) {
                        return id;
                    }
                }
            }
        }
    }
    return -1;
}
