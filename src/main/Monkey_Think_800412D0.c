#include "ctx.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    SVECTOR unk3C;
    s16 unk44;
    s16 unk46;
    u8 pad48[0x5E - 0x48];
    s16 unk5E;
    SVECTOR unk60;
    u8 pad68[0x70 - 0x68];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[0x78 - 0x76];
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 pad7D[0x84 - 0x7D];
    SVECTOR unk84;
    u8 pad8C[0x8E - 0x8C];
    s16 unk8E;
    u16 unk90;
    s16 unk92;
    s16 unk94;
    u8 pad96[0xBC - 0x96];
    VECTOR unkBC;
    u8 padCC[0xE2 - 0xCC];
    u8 unkE2;
    u8 padE3[0xF0 - 0xE3];
    s16 unkF0;
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x124 - 0xF6];
    s16 unk124;
    u16 unk126;
    u8 pad128[0x166 - 0x128];
    s16 unk166;
    u8 pad168[0x16C - 0x168];
    s32 unk16C;
    u8 pad170[0x174 - 0x170];
    u16 unk174;
    u8 pad176[0x20C - 0x176];
    s32 unk20C;
    u8 pad210[0x228 - 0x210];
    u32 unk228;
    u16 unk22C;
    u8 pad22E[0x230 - 0x22E];
    s32 unk230;
    u8 pad234[0x242 - 0x234];
    s16 unk242;
    s16 unk244;
    s16 unk246;
    union {
        u32 w;
        u8 b[4];
        u16 h[2];
    } unk248;
    u32 unk24C;
} Monkey;

typedef struct {
    u32 unk0;
    u32 unk4;
} StateInfo;

typedef struct {
    u32 unk0;
    u8 pad4[0x10 - 4];
    s16 unk10;
    u8 pad12[0x18 - 0x12];
} Entry18;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x1A - 6];
    s16 unk1A;
    u8 pad1C[0x88 - 0x1C];
} Entry88;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
} Hdr;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0x81BC - 0x8130];
    s32 unk81BC;
    s32 unk81C0;
    u8 pad81C4[0x8248 - 0x81C4];
    s32 unk8248;
} Gfx;

extern Monkey *D_800B4DC8_curMonkey;
extern Entry18 *D_800B4DC0;
extern Entry88 *D_800B4DB0;
extern Hdr *D_800B4DD4;
extern StateInfo D_800AEA20_monkeyActionInfo[];
extern Gfx D_800EC410;
extern u32 D_800AEC40;
extern u16 D_800AEC3A;

extern s32 func_80033B30(void);
extern s32 func_80033C20(void);
extern void func_800347F8(void);
extern void func_80034854(void);
extern void func_800330E8(void);
extern void func_8003C6F4(void);
extern void func_8003D9F4(void);
extern void func_8003DC9C(void);
extern void func_8003F1AC(void);
extern void func_8003F328(void);
extern void func_8003F4D4(void);
extern void func_8003F550(void);
extern void func_8003F88C(void);
extern void func_8003FD9C(void);
extern void func_8003CDA4(void);
extern s32 func_80033A5C(void);
extern void func_80037928(void);
extern void func_80040190(void);
extern void func_800331D0(void);
extern u16 func_80032E50(void);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void func_800359D4(void);
extern void func_800378E0(void);
extern void func_8003FB64(void);
extern void func_8003FC28(void);
extern s32 func_80033240(s32 a);
extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern void func_80035D38(void);
extern void func_8003FCF8(void);
extern void func_8004004C(void);
extern void func_800363C4(void);
extern void func_8003CC5C(s32);
extern void func_80036B44(void);
extern void func_80036B98(void);
extern s32 func_80033C54(void);
extern s32 func_80033A0C(void);
extern s32 func_80040D1C(s32);
extern s32 func_80033CA0(void);
extern s32 func_80043420(s32, s32, s32);
extern void func_80039220(void);
extern void func_8003B9E0(void);
extern void func_80033028(void);
extern void func_80033088(void);
extern s32 func_80039310(void);
extern void func_80035EC4(void);
extern s32 Game_NoQuitPending_8005DD14(void);
extern s16 func_800412A0(void);
extern void func_80035BF0(s32);
extern void func_8005B8A0(s32, s16, s32);
extern void Monkeys_SelectNearest_800426E4(void);
extern s32 func_80033C00(void);
extern void func_80030BF0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_800361D4(void);
extern s32 func_80034A14(s16);
extern int func_80032EA4(void);

// AI step for D_800B4DC8_curMonkey (a near monkey). A caught monkey (state 3)
// only counts down +0x90 (the capture flash). Otherwise it dispatches on the
// current action +0x78 to behaviour routines (e.g. actions 2/3/8/9/10/12/...
// -> func_8003C6F4 or func_8003D9F4, 0/1/11/22/... -> func_8003DC9C,
// 13/16/19/58 -> func_8003F1AC). D_800AEA20_monkeyActionInfo[action] holds
// per-action flag bits (+4) consulted along the way.
void Monkey_Think_800412D0(void) {
    VECTOR v;
    MATRIX m;
    SVECTOR sv2;
    SVECTOR sv;
    s32 flag;
    s32 t;
    s16 k;
    s32 q;
    u8 st;

    if (D_800B4DC8_curMonkey->unk174 != 0) {
        D_800B4DC8_curMonkey->unk174--;
    }
    flag = D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 5;
    flag &= 1;
    D_800B4DC8_curMonkey->unk248.w &= ~0x100000;
    if (D_800B4DC8_curMonkey->unk7A == 0 || D_800B4DC8_curMonkey->unk7A == 2) {
        return;
    }
    if (D_800B4DC8_curMonkey->unk78 != 2 && !func_80033B30() && D_800B4DC8_curMonkey->unk78 != 3 &&
        D_800B4DC8_curMonkey->unk78 != 8 && D_800B4DC8_curMonkey->unk78 != 10 && !func_80033C20() &&
        D_800B4DC8_curMonkey->unk78 != 0x1A && D_800B4DC8_curMonkey->unk78 != 0x35) {
        D_800B4DC8_curMonkey->unk94 = 0;
    }
    if (func_80033C20()) {
        func_800347F8();
    } else if (D_800B4DC8_curMonkey->unk94 <= 0 && D_800B4DC8_curMonkey->unk78 != 0 && D_800B4DC8_curMonkey->unk78 != 0x42 &&
               !((D_800B4DC8_curMonkey->unk248.w >> 25) & 1) && D_800B4DC8_curMonkey->unk78 != 7) {
        func_80034854();
    }
    D_800B4DC8_curMonkey->unk248.w &= ~0x2000000;
    if (D_800B4DC8_curMonkey->unk7A == 3) {
        D_800B4DC8_curMonkey->unk90--;
    } else {
        if ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 2) & 1) {
            func_800330E8();
        }
        switch (D_800B4DC8_curMonkey->unk78) {
        case 2:
        case 3:
        case 8:
        case 9:
        case 10:
        case 12:
        case 25:
        case 26:
        case 35:
        case 36:
        case 53:
        case 57:
            if (D_800B4DC8_curMonkey->unk79 == 1) {
                func_8003C6F4();
            } else {
                func_8003D9F4();
            }
            break;
        case 0:
        case 1:
        case 11:
        case 22:
        case 23:
        case 24:
        case 27:
        case 28:
        case 33:
        case 34:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 55:
        case 56:
        case 66:
            func_8003DC9C();
            break;
        case 13:
        case 16:
        case 19:
        case 58:
            func_8003F1AC();
            break;
        case 14:
        case 17:
        case 20:
        case 59:
            func_8003F328();
            break;
        case 15:
        case 18:
        case 21:
        case 60:
            func_8003F4D4();
            break;
        case 4:
        case 29:
            func_8003F550();
            break;
        case 44:
        case 45:
        case 46:
            func_8003F88C();
            break;
        case 49:
            func_8003FD9C();
            break;
        case 30:
        case 32:
            func_8003CDA4();
            break;
        case 54:
            if (!func_80033A5C()) {
                func_80037928();
            }
            break;
        case 7:
            func_80040190();
            break;
        case 50:
            if (func_80033A5C()) {
                break;
            }
            D_800B4DC8_curMonkey->unk78 = 0x33;
            D_800B4DC8_curMonkey->unk242++;
            func_800331D0();
            break;
        case 51:
            if (D_800B4DC8_curMonkey->unk242 == 7 && (u16)(func_80032E50() % 10) == 0) {
                func_800A3820(&sv, 0, 8);
                sv.vx = D_800B4DC8_curMonkey->unk24;
                sv.vy = D_800B4DC8_curMonkey->unk28 - 0x20;
                sv.vz = D_800B4DC8_curMonkey->unk2C;
                sv2 = sv;
                Effect_Spawn_80069918(0x110, &sv2);
            }
            if (D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk1A * 3) {
                if (func_80033A5C()) {
                    break;
                }
                D_800B4DC8_curMonkey->unk248.b[0]++;
                if (D_800B4DC8_curMonkey->unk248.b[0] < D_800B4DC8_curMonkey->unk246 ||
                    D_800B4DC8_curMonkey->unk244 >= D_800B4DC8_curMonkey->unk246) {
                    func_800331D0();
                    break;
                }
            }
            func_800359D4();
            break;
        case 52:
            if (func_80033A5C()) {
                break;
            }
            func_800378E0();
            func_80034854();
            break;
        case 61:
            func_8003FB64();
            break;
        case 62:
            func_8003FC28();
            break;
        case 63:
            if (!func_80033A5C()) {
                func_800378E0();
            }
            break;
        case 5:
        case 65:
            if (func_80033A5C()) {
                D_800B4DC8_curMonkey->unk92++;
                D_800B4DC8_curMonkey->unk70 = D_800B4DC8_curMonkey->unk70 * D_800B4DC8_curMonkey->unk166 / 0x8000;
                D_800B4DC8_curMonkey->unk72 = D_800B4DC8_curMonkey->unk72 * D_800B4DC8_curMonkey->unk166 / 0x8000;
                D_800B4DC8_curMonkey->unk74 = D_800B4DC8_curMonkey->unk74 * D_800B4DC8_curMonkey->unk166 / 0x8000;
                q = (400 - D_800B4DC8_curMonkey->unk92 * D_800B4DC8_curMonkey->unk92) / 250;
                k = (q < 0) ? 0 : q;
                D_800B4DC8_curMonkey->unk30 = -D_800B4DC8_curMonkey->unk70 * k;
                D_800B4DC8_curMonkey->unk38 = -D_800B4DC8_curMonkey->unk74 * k;
                break;
            }
            if (D_800B4DC8_curMonkey->unk78 == 5) {
                D_800B4DC8_curMonkey->unk92 = 5;
            } else {
                D_800B4DC8_curMonkey->unk92 = 0x28;
            }
            func_80033240(0x25);
            break;
        case 37:
            if (D_800B4DC8_curMonkey->unk92-- > 0) {
                break;
            }
            if (D_800B4DC8_curMonkey->unk228 & 0x8000) {
                func_80035D38();
                break;
            }
            func_80034F18(D_800B4DC8_curMonkey->unkF2, &v);
            D_800B4DC8_curMonkey->unk78 = 6;
            D_800B4DC8_curMonkey->unkBC = v;
            func_800331D0();
            break;
        case 64:
            if (func_80033A5C()) {
                break;
            }
            if (D_800B4DC8_curMonkey->unk228 & 0x8000) {
                func_80035D38();
                break;
            }
            if (!D_800B4DC8_curMonkey->unk79) {
                func_800363C4();
            } else {
                func_800378E0();
            }
            break;
        case 47:
            func_8003FCF8();
            break;
        case 48:
            func_8004004C();
            break;
        case 6:
            if (func_80033A5C()) {
                break;
            }
            if (!D_800B4DC8_curMonkey->unk79) {
                func_800363C4();
            } else {
                func_800378E0();
            }
            break;
        }
    }
    if (D_800B4DC8_curMonkey->unk78 == 50 || D_800B4DC8_curMonkey->unk78 == 51 || D_800B4DC8_curMonkey->unk78 == 52) {
        D_800B4DC8_curMonkey->unk18 = D_800EC410.unk81C0;
        D_800B4DC8_curMonkey->unk16C = D_800EC410.unk8248 + D_800B4DD4->unk1C;
    } else if (D_800B4DC8_curMonkey->unk18 != D_800EC410.unk81BC) {
        D_800B4DC8_curMonkey->unk18 = D_800EC410.unk81BC;
        D_800B4DC8_curMonkey->unk16C = D_800EC410.unk8248 + D_800B4DD4->unk18;
        func_800331D0();
    }
    if (D_800B4DC8_curMonkey->unk79 == 1 && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk4 == 0) {
        func_8003CC5C(0x22);
    }
    if ((D_800B4DC8_curMonkey->unk228 & 0x4000) || (D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 0x10) ||
        D_800B4DC8_curMonkey->unk78 == 0x1D) {
        if (!((D_800B4DC8_curMonkey->unk248.w >> 30) & 1)) {
            func_80036B44();
        }
    } else if ((D_800B4DC8_curMonkey->unk248.w >> 30) & 1) {
        func_80036B98();
    }
    if (D_800B4DC8_curMonkey->unk124 > 0) {
        D_800B4DC8_curMonkey->unk124--;
    }
    if (!func_80033A5C()) {
        func_800331D0();
    }
    if (!func_80033C54() && !(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 0x400) &&
        !(D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 0x40) && (st = D_800B4DC8_curMonkey->unk78, st != 0x1E) && st != 0x20 && (st < 0x2F || st > 0x30)) {
        if (D_800B4DC8_curMonkey->unk228 & 2) {
            if (func_80033A0C() && D_800B4DC8_curMonkey->unk78 == 0x1A) {
                D_800B4DC8_curMonkey->unk28 = func_80040D1C(1);
            } else if ((D_800B4DC8_curMonkey->unk228 & 0x20020) && func_80033CA0()) {
                D_800B4DC8_curMonkey->unk28 = func_80040D1C(0) + 0x100;
            } else {
                D_800B4DC8_curMonkey->unk28 = func_80040D1C(0);
            }
        } else if (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 0x400)) {
            D_800B4DC8_curMonkey->unk28 = func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C);
        }
    }
    if (func_80033C20() && (t = D_800AEC40 % 50) < 10) {
        func_80039220();
    }
    func_8003B9E0();
    if (D_800B4DC8_curMonkey->unk22C != 0) {
        D_800B4DC8_curMonkey->unk22C--;
    }
    if (!flag && ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 5) & 1) && !((D_800B4DC8_curMonkey->unk24C >> 1) & 1) &&
        !((D_800B4DC8_curMonkey->unk248.w >> 30) & 1)) {
        func_80033028();
    } else if (flag && !((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 5) & 1)) {
        func_80033088();
    }
    if (D_800B4DC8_curMonkey->unkE2 != 0) {
        D_800B4DC8_curMonkey->unkE2--;
    }
    if (D_800B4DC8_curMonkey->unk7A == 4 && !func_80033A0C() && !((D_800B4DC8_curMonkey->unk248.w >> 30) & 1) &&
        func_80039310()) {
        if (D_800B4DC8_curMonkey->unk78 == 0x20) {
        } else if (D_800B4DC8_curMonkey->unk78 == 0x1E && D_800B4DC8_curMonkey->unk230 > 0xF0) {
            if (D_800B4DC8_curMonkey->unk126 == 0xB) {
                func_80035EC4();
                D_800B4DC8_curMonkey->unk8E -= 0xC8;
            }
        } else if (D_800B4DC8_curMonkey->unk126 == 8 && Game_NoQuitPending_8005DD14()) {
            D_800B4DC8_curMonkey->unk7A = 3;
            func_80033088();
            D_800AEC3A = D_800B4DC8_curMonkey->unk7C;
        } else if (D_800B4DC8_curMonkey->unk126 == 0xB && D_800B4DC8_curMonkey->unkE2 == 0 && !(D_800B4DC8_curMonkey->unk228 & 0x80000)) {
            if (!(D_800B4DC8_curMonkey->unk228 & 0x8000)) {
                if (D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 0x400) {
                    goto skip;
                }
                if (D_800B4DC8_curMonkey->unk78 == 0x1A || D_800B4DC8_curMonkey->unk78 == 0x35 || D_800B4DC8_curMonkey->unk78 == 9) {
                    goto skip;
                }
                if (func_80033C20()) {
                    goto skip;
                }
            }
            t = D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 & 3;
            if (t == 1) {
                func_80033240(0x40);
            } else if (t >= 2) {
                switch (func_800412A0()) {
                case 0x10:
                default:
                    D_800B4DC8_curMonkey->unk8E -= 300;
                    func_80035BF0(0x40);
                    break;
                case 0x20:
                    D_800B4DC8_curMonkey->unk8E -= 400;
                    func_80035BF0(5);
                    break;
                case 0x30:
                    D_800B4DC8_curMonkey->unk8E -= 500;
                    func_80035BF0(0x41);
                    break;
                }
            }
        }
    }
skip:
    if (D_800EC410.unk812E == 0x46 && D_800B4DC8_curMonkey->unk8E < 0) {
        func_8005B8A0(10, 0, 0);
        D_800B4DC8_curMonkey->unk7A = 2;
        Monkeys_SelectNearest_800426E4();
        return;
    }
    if (D_800B4DC8_curMonkey->unk90 == 0) {
        D_800B4DC8_curMonkey->unk7A = 2;
        Monkeys_SelectNearest_800426E4();
    }
    if (D_800B4DC8_curMonkey->unk78 != 9 && !func_80033C00() && D_800B4DC8_curMonkey->unk78 != 0x29 && D_800B4DC8_curMonkey->unk78 != 0x2B) {
        func_80030BF0(&D_800B4DC8_curMonkey->unk84, &m);
        func_800300D0(&m, &D_800B4DC8_curMonkey->unk60, &D_800B4DC8_curMonkey->unk60);
        func_80030200(&D_800B4DC8_curMonkey->unk60, &D_800B4DC8_curMonkey->unk60);
    }
    D_800B4DC8_curMonkey->unk3C = D_800B4DC8_curMonkey->unk60;
    if (((D_800B4DC8_curMonkey->unk248.h[1] & 3) == 1 || (D_800B4DC8_curMonkey->unk248.h[1] & 3) == 2) && D_800B4DC8_curMonkey->unkF0 <= 0) {
        D_800B4DC8_curMonkey->unkF0++;
    } else if (D_800B4DC8_curMonkey->unk79 == 0 && ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 6) & 1) && func_800361D4()) {
        if (!func_80034A14(D_800B4DC8_curMonkey->unkF4) ||
            ((D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 4) && D_800B4DC8_curMonkey->unk22C == 0) ||
            ((D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 8) && !func_80033A0C() &&
             D_800B4DC8_curMonkey->unk20C < D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10)) {
            if (D_800B4DC8_curMonkey->unk78 == 0x33) {
                func_800359D4();
            } else if (D_800B4DC8_curMonkey->unk78 != 0x34) {
                func_800363C4();
            }
        }
    }
    if (((D_800B4DC8_curMonkey->unk248.w >> 19) & 1) && !func_80033B30()) {
        D_800B4DC8_curMonkey->unk248.w &= ~0x80000;
    }
    D_800B4DC8_curMonkey->unk5E = func_80032EA4();
    if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 4) & 1) && !func_80033A0C()) {
        D_800B4DC8_curMonkey->unk46 = -0x100;
    } else {
        D_800B4DC8_curMonkey->unk46 = 0x100;
    }
    if (D_800B4DC8_curMonkey->unk78 == 0x1E || D_800B4DC8_curMonkey->unk78 == 0x20) {
        D_800B4DC8_curMonkey->unk46 = 0x100;
    }
}
