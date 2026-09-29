#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[0x812E - 0x812A];
    u16 unk812E;
    u8 pad8130[0x8144 - 0x8130];
    u16 unk8144;
    u8 pad8146[0x815C - 0x8146];
    u16 unk815C;
    u16 unk815E;
    u8 pad8160[0x8170 - 0x8160];
    s16 unk8170;
    s16 unk8172;
} Game;

typedef struct {
    u8 pad0[0xA1];
    u8 unkA1;
    u8 unkA2;
} State;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Msg;

extern Game D_800EC410;
extern State D_800F51E0_gadgets;
extern Msg D_800F4E70;
extern void Sound_PlaySE_800878D0(s32);
extern void func_8005E7C4(s32);
extern void func_800956E0(s32, s32);
extern void func_8005DDA8(s32);
extern void func_800959A0(s32);
extern void func_80084A34(s32);

void func_80078A78(s16 arg0) {
    s32 snd;
    s32 n;
    s32 k;
    s32 x;

    snd = arg0;
    if (snd == 4) {
        snd = 0xE;
    } else if (snd == 2) {
        snd = 0xD;
    } else {
        snd = 0x7A;
    }
    Sound_PlaySE_800878D0(snd);
    switch (arg0) {
    case 1:
        func_8005E7C4(1);
        break;
    case 2:
        D_800EC410.unk8144++;
        if (D_800EC410.unk8144 > 100) {
            D_800EC410.unk8144 = 100;
        }
        func_800956E0(0, 1);
        break;
    case 3:
    case 5:
        if (D_800EC410.unk8128 == 19) {
            k = 5;
            if (arg0 == 3) {
                k = 1;
            }
            func_8005DDA8(k);
        } else {
            n = D_800EC410.unk8170;
            k = 1;
            if (arg0 == 5) {
                k = 5;
            }
            n += k;
            D_800F4E70.unk2 = k;
            D_800F4E70.unk3 = 3;
            if (n >= 100) {
                D_800EC410.unk8144++;
                n -= 100;
                if (D_800EC410.unk8144 > 100) {
                    D_800EC410.unk8144 = 100;
                }
                Sound_PlaySE_800878D0(0xD);
                func_800956E0(0, 1);
            }
            D_800EC410.unk8170 = n;
            func_800959A0(0);
        }
        break;
    case 4:
        D_800EC410.unk8172++;
        if (D_800EC410.unk8172 > 60) {
            D_800EC410.unk8172 = 60;
        }
        func_80084A34(D_800EC410.unk812E);
        break;
    case 6:
        x = D_800F51E0_gadgets.unkA1;
        if (x < D_800EC410.unk815C) {
            x++;
        }
        D_800F51E0_gadgets.unkA1 = x;
        break;
    case 7:
        x = D_800F51E0_gadgets.unkA2;
        if (x < D_800EC410.unk815E) {
            x++;
        }
        D_800F51E0_gadgets.unkA2 = x;
        break;
    }
}
