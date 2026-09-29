#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    s32 unk0;
    u8 pad4[0x812C - 4];
    u16 unk812C;
    u16 unk812E;
    u16 unk8130;
    u16 unk8132;
    u8 unk8134;
    u8 pad8135[3];
    u16 unk8138;
    s16 unk813A;
} Game;

extern Game D_800EC410;
extern Vec8 D_800A5FB0;
extern s32 D_800E3950;
extern void func_80079ED8(void);
extern s32 Stage_IsTimed_80097758(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void func_800956E0(s32, s32);
extern void func_80095324(s32);
extern void func_8005E45C(s32);
extern s32 func_80079F2C(void);
extern void func_80028870(Vec8 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_800870A8(s32);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void func_80011208(void);
extern s32 Load_Poll_800116C0(void);

s32 func_80079B70(void) {
    Vec8 v;
    u8 m;

    v = D_800A5FB0;
    switch (D_800EC410.unk8138) {
    case 0:
        break;
    case 1:
        m = D_800EC410.unk8134;
        if (m != 1 && m != 13 && m != 2) {
            D_800EC410.unk8138 = 0;
            break;
        }
        func_80079ED8();
        if (--D_800EC410.unk813A > 0) {
            return 0;
        }
        D_800EC410.unk813A = 0;
        D_800EC410.unk8138 = 0;
        switch (D_800EC410.unk8134) {
        case 1:
            if (Stage_IsTimed_80097758() == 0 && D_800EC410.unk812C != 33) {
                Game_Transition_8005D130(0x18, D_800EC410.unk812E, D_800EC410.unk8132);
            } else {
                Game_Transition_8005D130(0x19, D_800EC410.unk812E, D_800EC410.unk8132);
            }
            break;
        case 13:
            Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
            func_800956E0(0, 0);
            func_80095324(0);
            func_8005E45C(0);
            return 0;
        default:
            Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
            break;
        }
        break;
    case 4:
        func_80079F2C();
        if (--D_800EC410.unk813A > 0) {
            return 0;
        }
        D_800EC410.unk813A = 0;
        D_800EC410.unk8138 = 0;
        Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
        break;
    case 2:
        func_80079ED8();
        if (++D_800EC410.unk813A < 48) {
            return 0;
        }
        D_800EC410.unk8138 = 0;
        D_800EC410.unk813A = 0;
        func_80028870(&v, 0, 0, 0);
        func_800286EC(0);
        return -1;
    case 3:
        func_80079ED8();
        if (++D_800EC410.unk813A < 48) {
            return 0;
        }
        D_800EC410.unk8138 = 0;
        D_800EC410.unk813A = 0;
        func_800870A8(2);
        func_80028870(&v, 0, 0, 0);
        func_800286EC(0);
        while (D_800E3950 != 0) {
            D_800EC410.unk0++;
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        func_80011208();
        while (Load_Poll_800116C0() >= 0) {
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        Game_Transition_8005D130(0xD, D_800EC410.unk812E, D_800EC410.unk8132);
        break;
    }
    return 0;
}
