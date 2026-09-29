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
    u8 pad3C[0x44 - 0x3C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[2];
    s16 unk4E;
    s32 unk50;
    u8 pad54[0x60 - 0x54];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x78 - 0x6E];
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 pad7D[0x84 - 0x7D];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[2];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    u8 pad94[0xBC - 0x94];
    VECTOR unkBC;
    u8 padCC[0xD5 - 0xCC];
    u8 unkD5;
    u8 unkD6;
    u8 padD7;
    u8 unkD8;
    u8 unkD9;
    u8 padDA[0xEA - 0xDA];
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2[6];
    u8 padFE[0x154 - 0xFE];
    s32 unk154;
    s16 unk158;
    u8 pad15A[2];
    s32 unk15C;
    s32 unk160;
    u8 pad164[2];
    s16 unk166;
    s16 unk168;
    u8 pad16A[2];
    s32 unk16C;
    u8 pad170[0x220 - 0x170];
    s16 unk220;
    u8 pad222[0x228 - 0x222];
    u32 unk228;
    u8 pad22C[0x248 - 0x22C];
    u32 unk248;
} Monkey;

typedef struct {
    u32 unk0;
    u8 pad4[0xB - 4];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} Entry18;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[8][8];
} Tbl;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Hdr;

typedef struct {
    u8 pad0[0x8174];
    u8 unk8174[8];
    u8 pad817C[0x81BC - 0x817C];
    s32 unk81BC;
    u8 pad81C0[0x8248 - 0x81C0];
    s32 unk8248;
} Gfx;

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk8;

extern Monkey *D_800B4DC8_curMonkey;
extern Hdr *D_800B4DD4;
extern Gfx D_800EC410;
extern s16 D_800B4DD8;
extern s16 D_800AEC48;
extern Tbl *D_800B4DCC;
extern Entry18 *D_800B4DC0;
extern Unk8 D_800AEA20_monkeyActionInfo[];

extern u16 func_80032E50(void);
extern void func_80033028(void);
extern s32 func_80040DB0(s16);
extern void func_80034F18(u16, VECTOR *);
extern s32 func_8003388C(s16, s16);
extern void func_800331D0(void);
extern s32 func_80033A0C(void);
extern void func_80039B50(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void func_8003B694(s16, s16);
extern void func_80037928(void);
extern s32 func_80043420(s32, s32, s32);
extern void func_80034854(void);
extern void Monkey_SelectLOD_8003A35C(void);
extern void func_80033240(s32);

void func_8003A434(s16 arg0, u8 arg1, u8 arg2) {
    VECTOR vec;
    s32 i;
    s32 k;
    s32 id;
    u16 t;

    D_800B4DC8_curMonkey->unk7C = arg0;
    D_800B4DC8_curMonkey->unk7B = arg2;
    if (D_800B4DC8_curMonkey->unk7A == 1) {
        D_800B4DC8_curMonkey->unk7A = arg1;
        if (!((D_800B4DC8_curMonkey->unk248 >> 30) & 1) && arg1 == 4) {
            func_80033028();
        }
        return;
    }
    D_800B4DC8_curMonkey->unk7A = arg1;
    if (arg1 == 2) {
        return;
    }
    D_800B4DC8_curMonkey->unk154 = -1;
    D_800B4DC8_curMonkey->unk15C = -1;
    D_800B4DC8_curMonkey->unk248 &= ~0x200000;
    D_800B4DC8_curMonkey->unk158 = 0;
    D_800B4DC8_curMonkey->unk160 = -1;
    D_800B4DC8_curMonkey->unk220 = 0xC8;
    D_800B4DC8_curMonkey->unk4E = 0;
    D_800B4DC8_curMonkey->unk79 = 0;
    D_800B4DC8_curMonkey->unk8C = 0x64;
    D_800B4DC8_curMonkey->unk8E = 0x3E8;
    D_800B4DC8_curMonkey->unk60 = 0x1000;
    D_800B4DC8_curMonkey->unk68 = 0x1000;
    D_800B4DC8_curMonkey->unk168 = 0x50;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x62) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x64) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6A) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6C) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x84) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x86) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x88) = 0;
    D_800B4DC8_curMonkey->unk166 = 0xC8;
    D_800B4DC8_curMonkey->unkD8 = 0;
    D_800B4DC8_curMonkey->unkD9 = 0;
    D_800B4DC8_curMonkey->unk16C = D_800EC410.unk8248 + D_800B4DD4->unk18;
    if (D_800B4DC8_curMonkey->unkD6 == 0) {
        id = func_80032E50() % D_800B4DD8;
    } else {
        { s32 kk = func_80032E50() % D_800B4DC8_curMonkey->unkD6;
        id = D_800B4DCC->unk8[arg0 % D_800AEC48][kk]; }
    }
    if (id == -1) {
        id = func_80032E50() % D_800B4DD8;
    }
    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->unkF2[i] = id;
    }
    func_80040DB0(D_800B4DC8_curMonkey->unkF2[0]);
    func_80034F18(id, &vec);
    if (!(D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[1]].unk0 & 0x400) || D_800EC410.unk8174[D_800B4DC8_curMonkey->unk7C] != 5) {
        D_800B4DC8_curMonkey->unk24 = vec.vx;
        D_800B4DC8_curMonkey->unk28 = vec.vy;
        D_800B4DC8_curMonkey->unk2C = vec.vz;
    }
    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->unkF2[i] = id;
    }
    if (func_80033A0C() != 0) {
        { u16 r = func_80032E50();
        t = D_800B4DC8_curMonkey->unkF2[0];
        k = r % D_800B4DC0[t].unkB; }
        D_800B4DC8_curMonkey->unkF2[0] = func_8003388C(t, k);
    }
    if (!((D_800B4DC8_curMonkey->unk248 >> 30) & 1) && arg1 == 4) {
        func_80033028();
    }
    D_800B4DC8_curMonkey->unk50 = 0;
    D_800B4DC8_curMonkey->unk18 = D_800EC410.unk81BC;
    D_800B4DC8_curMonkey->unk90 = 1;
    D_800B4DC8_curMonkey->unk66 = 2;
    func_800331D0();
    D_800B4DC8_curMonkey->unk44 = 0x40;
    D_800B4DC8_curMonkey->unk30 = 0;
    D_800B4DC8_curMonkey->unk34 = 0;
    D_800B4DC8_curMonkey->unk38 = 0;
    if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 4) & 1) && func_80033A0C() == 0) {
        D_800B4DC8_curMonkey->unk46 = -0x100;
    } else {
        D_800B4DC8_curMonkey->unk46 = 0x100;
    }
    if (func_80033A0C() != 0 || (D_800B4DC8_curMonkey->unk228 & 0x2000000)) {
        D_800B4DC8_curMonkey->unk4A = -0x4000;
    } else {
        D_800B4DC8_curMonkey->unk4A = -0x8000;
    }
    D_800B4DC8_curMonkey->unk48 = 0;
    D_800B4DC8_curMonkey->unk92 = 0;
    D_800B4DC8_curMonkey->unkEA = 0;
    D_800B4DC8_curMonkey->unkEE = 0;
    D_800B4DC8_curMonkey->unkF0 = 0;
    D_800B4DC8_curMonkey->unk248 &= ~0x10000000;
    D_800B4DC8_curMonkey->unk248 &= ~0x20000000;
    D_800B4DC8_curMonkey->unkEC = -1;
    D_800B4DC8_curMonkey->unk248 &= ~0x40000000;
    D_800B4DC8_curMonkey->unk248 &= ~0x80000000;
    D_800B4DC8_curMonkey->unk248 &= ~0x30000;
    if (D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[0]].unk0 & 0x400) {
        if (D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[1]].unkB == 1) {
            D_800B4DC8_curMonkey->unkF2[0] = func_8003388C(D_800B4DC8_curMonkey->unkF2[0], 0);
            func_80034F18(D_800B4DC8_curMonkey->unkF2[0], &vec);
        } else {
            vec.vx += 100;
            vec.vy += 100;
            vec.vz += 100;
        }
        D_800B4DC8_curMonkey->unkBC = vec;
        func_80039B50();
    } else {
        func_80034F18(D_800B4DC8_curMonkey->unkF2[0], &vec);
        D_800B4DC8_curMonkey->unkBC = vec;
        D_800B4DC8_curMonkey->unk24 -= 2;
        D_800B4DC8_curMonkey->unk2C -= 2;
        if (D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[0]].unk0 & 0x40) {
            D_800B4DC8_curMonkey->unkBC.vx = D_800B4DC8_curMonkey->unk24 + 500;
            D_800B4DC8_curMonkey->unkBC.vy = D_800B4DC8_curMonkey->unk28;
            D_800B4DC8_curMonkey->unkBC.vz = D_800B4DC8_curMonkey->unk2C + 500;
            func_80039B50();
        } else {
            func_80039B50();
            Monkey_SelectNode_8003B094(0, 1);
        }
    }
    func_80040DB0(D_800B4DC8_curMonkey->unkF2[1]);
    func_8003B694(D_800B4DC8_curMonkey->unkF2[1], D_800B4DC8_curMonkey->unkF2[0]);
    func_80037928();
    if (!(D_800B4DC8_curMonkey->unk228 & 2) && !(D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[0]].unk0 & 0x400)) {
        D_800B4DC8_curMonkey->unk28 = func_80043420(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28 - 0xC8, D_800B4DC8_curMonkey->unk2C);
    }
    func_80034854();
    D_800B4DC8_curMonkey->unkD5 = 0xFF;
    Monkey_SelectLOD_8003A35C();
    if (D_800B4DC0[(u16)D_800B4DC8_curMonkey->unkF2[0]].unk0 & 0x40) {
        func_80033240(0xB);
    }
    if (func_80033A0C() != 0) {
        func_80033240(0xB);
    }
}
