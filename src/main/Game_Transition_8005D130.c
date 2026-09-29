#include "ctx.h"

typedef struct Rect8 {
    s16 x, y, w, h;
} Rect8;

typedef struct Game {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x28 - 0xE];
    u8 unk28;
    u8 pad29[0x40A0 - 0x29];
    u8 unk40A0;
    u8 pad40A1[0x8100 - 0x40A1];
    s32 unk8100;
    u8 pad8104[0x8128 - 0x8104];
    u16 unk8128;
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
    u16 pad8130;
    u16 unk8132;
    u16 unk8134;
    u16 pad8136;
    u16 unk8138;
    u16 unk813A;
    u16 unk813C;
    u16 unk813E;
    u8 pad8140[4];
    u16 unk8144;
    u8 pad8146[2];
    s32 unk8148;
    u8 pad814C[0x8158 - 0x814C];
    u16 unk8158;
    u8 pad815A[0x8160 - 0x815A];
    u16 unk8160;
    u8 pad8162[0x816E - 0x8162];
    u16 unk816E;
} Game;

typedef struct Save {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Save;

typedef struct Player {
    u8 pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0xE8 - 0x3C];
    s16 unkE8;
    u8 padEA[0xF2 - 0xEA];
    u8 unkF2;
    u8 unkF3;
} Player;

extern Game D_800EC410;
extern Player D_800EC2A0_player;
extern Save D_800E3950;
extern s32 D_800E3958;
extern s32 D_800E3960;
extern s16 D_800EC388;
extern s16 D_800B02A2;
extern Rect8 D_800A59C0;

extern void func_8005DD58(void);
extern void func_80096794(s32);
extern void func_8003274C(void);
extern void Room_Enter_80031B80(s32, s32);
extern void func_8007B3D4(s32);
extern void func_80028870(Rect8 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8005DD48(void);
extern void func_800973C0(s32);
extern void func_800870A8(s32);
extern s32 func_80086FD8(s32, s32);
extern void func_80087534(void);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80095000(void);
extern void func_80095028(void);
extern void func_80096440(s32, s32);
extern void func_80096EEC(void);
extern void Sound_FadeOutBGM_800876E4(void);
extern void func_80048450(void);
extern void func_8004B530(void);
extern void func_80097CDC(void);
extern void func_80096718(s32);
extern void func_800114D8(s32);
extern void func_8009708C(s32);
extern s32 func_800115F4(s16, s16);
extern void func_80011208(void);
extern void func_8005DEBC(void);
extern void func_8005DD74(s32);
extern void func_8009551C(void);
extern void func_8009554C(void);
extern void func_80011F6C(s32);
extern void func_80095668(void);
extern void func_8013EA24(void);

// Starts a transition: stores `mode` as the exit reason D_800EC410+0x8134 and
// runs its setup. The in-game loop (Game_InGame_8005BF90) keeps running until
// the transition completes, then maps the reason to the next game mode.
// Reasons seen in PCSX-Redux or followed through the code (docs/game-modes.md):
//   1 enter a room, 3 playing, 7 leave to the level select (Time Station pad,
//   pause QUIT), 0x13 -> 0x14 -> 8 reached the stage exit/goal, 10 death
//   (takes a life; at 0 lives -> 9, game over), 0xB respawn, 0x18/0x19 stage
//   arrival, 16 monkey caught (+0x816E++), 0x1C pause Retry, 0x20 / 0x22 attract demo ended / interrupted.
// While the reason is 0x20 or 0x22 further requests are ignored.
s32 Game_Transition_8005D130(s32 mode, s32 arg1, s32 arg2) {
    Rect8 r;
    Game *g;
    s32 v;

    r = D_800A59C0;
    g = (Game *)((u8 *)&D_800EC410 + 0x8000);
    if ((u8)D_800EC410.unk8134 == 0x20 || (u8)D_800EC410.unk8134 == 0x22) {
        return 0;
    }
    D_800EC410.unk8134 = mode;
    switch (mode & 0xFF) {
    case 1:
        D_800E3950.unk4 = -1;
        D_800E3950.unk8 = 0;
        D_800E3950.unk10 = -1;
        func_8005DD58();
        D_800B02A2 = 0;
        D_800EC410.unk8148 = 0;
        if (D_800EC410.unk812E != 0x56) {
            func_80096794(arg1);
            func_8003274C();
        }
        Room_Enter_80031B80(arg1, arg2);
        D_800EC410.unk8138 = 1;
        D_800EC410.unk813A = 0x30;
        if (D_800EC410.unk812A == 3) {
            break;
        }
        if (D_800EC410.unk812E == 0x4E) {
            break;
        }
        if (D_800EC410.unk812E == 0x56) {
            break;
        }
        if (D_800EC410.unk812C == 0x21) {
            break;
        }
        func_8007B3D4(0xC);
        break;
    case 2:
        func_80028870(&r, 0, 0, 0);
        func_800286EC(0);
        func_8005DD48();
        func_800973C0(arg1);
        if (arg1 == 0x35 || arg1 == 0x18) {
            func_800870A8(2);
        }
        if (func_80086FD8(arg1, D_800EC410.unk812E)) {
            func_800870A8(3);
        }
        if ((u32)(arg1 - 0x36) < 2 || arg1 == 0x19 || arg1 == 0x49) {
            func_80087534();
        }
        Room_Enter_80031B80(arg1, arg2);
        D_800EC410.unk8138 = 4;
        D_800EC410.unk813A = 0x18;
        Sound_PlaySE_800878D0(0x7B);
        break;
    case 13:
        func_8005DD48();
        D_800B02A2 = 0;
        func_800973C0(arg1);
        if (arg1 != 0x35 && arg1 != 0x18 && arg1 != 0x57 && arg1 != 0x48) {
            func_80087534();
        }
        func_8003274C();
        Room_Enter_80031B80(arg1, arg2);
        D_800EC410.unk40A0 = 0;
        D_800EC410.unk28 = 0;
        D_800EC410.unk8138 = 1;
        D_800EC410.unk813A = 0x30;
        break;
    case 24:
        func_80095000();
        break;
    case 25:
        func_80095028();
        break;
    case 27:
        func_80096440(0xA, 5);
    case 7:
        func_80096EEC();
    case 21:
    case 23:
    case 28:
    case 30:
        if ((mode & 0xFF) != 0x1B) {
            func_8007B3D4(0xD);
            D_800EC410.unk8100 = 6;
        } else {
            func_8007B3D4(0xB);
        }
    case 26:
    case 31:
    case 32:
    case 34:
        Sound_FadeOutBGM_800876E4();
        D_800EC410.unk8138 = 2;
        D_800EC410.unk813A = 0;
        func_80048450();
        func_8004B530();
        if ((mode & 0xFF) == 0x20 || (mode & 0xFF) == 0x22) {
            func_8007B3D4(0xB);
        }
        break;
    case 29:
        func_80097CDC();
        func_80096718(D_800EC410.unk812C);
    case 22:
        D_800EC410.unk8100 = -1;
        D_800EC2A0_player.unk38 = 0;
        D_800EC2A0_player.unk34 = 0;
        D_800EC2A0_player.unk30 = 0;
        Sound_FadeOutBGM_800876E4();
        D_800EC410.unk8138 = 2;
        D_800EC410.unk813A = 0;
        break;
    case 9:
        Sound_FadeOutBGM_800876E4();
        if (++D_800EC410.unk8160 >= 0x100) {
            D_800EC410.unk8160 = 0xFF;
        }
    case 8:
        if (D_800EC410.unk812C == 0x21) {
            Game_Transition_8005D130(0x20, D_800EC410.unk812E, D_800EC410.unk8132);
            break;
        }
        if ((mode & 0xFF) == 8) {
            func_80096718(D_800EC410.unk812C);
        }
        func_80096EEC();
        D_800EC410.unk8138 = 2;
        D_800EC410.unk813A = 0;
        break;
    case 3:
    case 12:
        D_800E3950.unk4 = -1;
        D_800E3950.unk10 = -1;
        break;
    case 4:
        D_800E3960 = -1;
        func_800114D8(arg1);
        break;
    case 6:
        func_8005DD58();
        func_8009708C(arg1);
        if (func_800115F4(D_800EC410.unk812E, arg1)) {
            func_800870A8(1);
        }
        Sound_PlaySE_800878D0(0x7B);
        func_80011208();
        D_800EC410.unk813A = 0;
        if (D_800EC410.unk8158 == 1) {
            D_800EC2A0_player.unkF2 = D_800EC2A0_player.unkF3;
        }
        func_8005DEBC();
        D_800EC410.unk813E = 1;
        D_800EC410.unk813C = D_800EC410.unkC;
        break;
    case 10:
        func_8005DD58();
        if (D_800EC410.unk812C == 0x21) {
            Game_Transition_8005D130(0x20, D_800EC410.unk812E, D_800EC410.unk8132);
            break;
        }
        if (D_800EC410.unk812A == 3) {
            Game_Transition_8005D130(0x1A, D_800EC410.unk812E, D_800EC410.unk8132);
            break;
        }
        if ((u16)(D_800EC410.unk812C - 0x1F) >= 2 && D_800EC410.unk8128 != 0x13) {
            D_800EC410.unk8144--;
        }
        if (D_800EC410.unk8128 == 0x13) {
            func_8005DD74(0xA);
        }
        D_800EC410.unk40A0 = 1;
        D_800EC410.unk28 = 1;
        if (D_800EC410.unk8144 == 0) {
            Game_Transition_8005D130(9, D_800EC410.unk812E, D_800EC410.unk8132);
            break;
        }
        D_800E3958 = 0;
        Game_Transition_8005D130(0xB, D_800EC410.unk812E, D_800EC410.unk8132);
        break;
    case 11:
        func_8005DD58();
        D_800E3950.unk4 = -1;
        D_800E3950.unk8 = 0;
        D_800E3950.unk10 = -1;
        func_8009708C(arg1);
        Sound_FadeOutBGM_800876E4();
        D_800EC388 = 0;
        D_800EC410.unk8138 = 3;
        D_800EC410.unk813A = 0;
        func_800114D8(arg1);
        break;
    case 16:
        D_800EC410.unk816E++;
        func_8007B3D4(8);
        break;
    case 17:
        Game_Transition_8005D130(3, D_800EC410.unk812E, D_800EC410.unk8132);
        break;
    case 18:
        func_8005DD58();
        func_80097CDC();
        func_8009551C();
        break;
    case 19:
        func_8007B3D4(9);
        func_8009554C();
        func_80011F6C(0x39);
        break;
    case 20:
        func_80095668();
        break;
    case 33:
        func_8013EA24();
        D_800EC410.unk8100 = 1;
        break;
    case 5:
    case 14:
    case 15:
        break;
    }
    return 0;
}
