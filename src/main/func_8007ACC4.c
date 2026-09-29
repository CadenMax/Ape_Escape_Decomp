#include "ctx.h"

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[4];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x98 - 0x26];
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 unkA0;
} State;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5E - 0x30];
    u16 unk5E;
    u8 pad60[0x70 - 0x60];
    s32 unk70;
    u8 pad74[0xF2 - 0x74];
    u8 unkF2;
    u8 unkF3;
    u8 padF4[0x12C - 0xF4];
    s32 unk12C;
} Cam;

extern State D_800F51E0;
extern s32 D_800F51E8;
extern Cam D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69C2;
extern u8 D_800E69D6;
extern void func_8007A1E0(s32);
extern void func_8007AAC4(void);
extern void func_8001F8A4(void);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8007A364(void);
extern void func_8004B4D8(void);
extern void func_80099440(s32, s32, s32);
extern void func_8004AA44(void);
extern void func_8004B530(void);
extern void func_8006DB28(void);
extern void func_80099E00(void);
extern void func_80064268(s32);
extern void func_80067A7C(void);
extern s32 func_8007F634(void);
extern void func_8006CE40(void);
extern void func_8006D004(void);

s32 func_8007ACC4(s32 a, s32 b) {
    switch (b) {
    case 6:
        if (a != b) func_8007A1E0(6);
        break;
    case 0:
        if (a != 0) func_8007A1E0(0);
        break;
    case 2:
        if (a != b) func_8007A1E0(2);
        break;
    case 4:
        func_8007A1E0(4);
        break;
    }
    switch (a) {
    case 0:
        if (b != 0) {
            func_8007AAC4();
            func_8001F8A4();
        }
        break;
    case 6:
        if (b != 6) {
            D_800F51E8 = 0;
        }
        break;
    case 3:
        if (D_800EC392_heldGadget == a) {
            D_800F51E0.unk9A = 28;
            D_800F51E0.unkA0 = (D_800F51E0.unkA0 + 1) % 3;
            Sound_PlaySE_800878D0(3);
            func_8007A364();
        } else {
            D_800F51E0.unk9C = 1;
            D_800F51E0.unk98 = 400;
            D_800F51E0.unkA0 = 0;
            D_800F51E0.unk24 = 0;
        }
        if (D_800E69C2 == 1) {
            func_8004B4D8();
        }
        break;
    case 7:
        if ((D_800EC2A0_player.unk70 & 0xF0) != 0xC0 && b == a) {
            func_80099440(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
            func_8004AA44();
            Sound_PlaySE_800878D0(0x2E);
        }
        if (D_800E69D6 == 1) {
            func_8004B530();
        }
        break;
    case 4:
        D_800F51E0.unk4 = 0;
        D_800F51E0.unk8 = 0;
        D_800F51E0.unkC = 0;
        D_800F51E0.unk10 = 0;
        D_800F51E0.unk14 = 0;
        D_800F51E0.unk20 = -1;
        D_800F51E0.unk22 = -1;
        func_8006DB28();
        break;
    case 2:
        if (b != 2) {
            func_80099E00();
        }
        break;
    case 5:
        D_800F51E0.unk4 = 0x400;
        *(s16 *)&D_800F51E0.unk8 = 0;
        D_800F51E0.unk14 = 0;
        D_800F51E0.unk18 = 0;
        D_800F51E0.unk6 = 0x400;
        break;
    case 1:
        break;
    }
    D_800EC2A0_player.unkF2 = a;
    D_800EC2A0_player.unkF3 = b;
    if (a != 3 && D_800E69D6 == 1) {
        func_8004B530();
    }
    if (b != a) {
        if (b != -1 && a != 9) {
            Sound_PlaySE_800878D0(0x24);
        }
        if (D_800EC2A0_player.unk5E >= 0x80) {
            func_80064268(D_800EC2A0_player.unk12C > D_800EC2A0_player.unk28 ? 0x24 : 0);
        }
        func_80067A7C();
        if (func_8007F634() == 0) {
            func_8006CE40();
        }
        if (a == 7) {
            func_8006D004();
        }
        return 1;
    }
    return 0;
}
