#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct GameState {
    u32 unk0;
    u8 pad4[0x812E - 4];
    u16 unk812E;
} GameState;

typedef struct Player {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Player;

typedef struct Actor {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    s16 unk5E;
    char pad60[0x7C - 0x60];
    s8 unk7C;
    char pad7D[0x7F - 0x7D];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA8 - 0x8C];
    s16 unkA8;
    char padAA[0xCF - 0xAA];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Actor;

extern GameState D_800EC410;
extern Player D_800EC2A0_player;
extern s32 D_800EC2D8;
extern s32 D_80143168;
extern s32 D_80143164;
extern s32 D_80143160;

extern void func_8013E8A8(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_800881F8(s32);
extern void func_800570F4(Actor *, s32);
extern void func_80052058(Actor *, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E560(Actor *);
extern s32 func_8013E768(Actor *);
extern void func_8013E848(Actor *);
extern void func_8013E688(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013E7EC(Actor *);

void func_8013E9D8(Actor *arg0) {
    s32 d;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013E8A8(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (D_80143168 != 0) {
        D_80143168--;
    }
    if (arg0->unkA8 != 0) {
        arg0->unkA8 -= 10;
        if (D_800EC410.unk812E == 9) {
            D_800EC2A0_player.unk30 = -arg0->unkA8 / 2;
            D_800EC2A0_player.unk38 = -arg0->unkA8 / 2 - 10;
        } else {
            D_800EC2D8 = arg0->unkA8;
        }
        if (arg0->unkA8 == 0) {
            if (arg0->unk7C != -1) {
                func_800881F8(arg0->unk7C);
                arg0->unk7C = -1;
            }
        }
    }
    switch (arg0->unk80) {
    case 1:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        if (arg0->unkCF == 1) {
            arg0->unk80 = 2;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            func_80052058(arg0, 0x4E);
            arg0->unkCF = 0;
        }
        break;
    case 2:
        if (arg0->unk88[arg0->unk7F].unk2 - 2 < arg0->unk5C) {
            arg0->unk80 = 3;
            Obj_Countdown_800558AC(arg0, 10);
        }
        break;
    case 3:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E7EC(arg0);
        }
        break;
    case 4:
        func_8013E560(arg0);
        if (func_8013E768(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 8;
            arg0->unk7F = 5;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            D_80143164 = 0;
        }
        break;
    case 5:
        if ((arg0->unk7F == 2 || arg0->unk7F == 3) && D_80143160 == 3) {
            arg0->unk5C += 3;
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk0 + 0x1F) {
                if (arg0->unk7F == 2) {
                    arg0->unk7F = 8;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                } else {
                    arg0->unk7F = 7;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                }
            }
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E848(arg0);
        }
        break;
    case 9:
        func_8013E688(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 7;
            if (D_800EC410.unk0 & 1) {
                arg0->unk7F = 10;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                D_80143164 = 1;
            } else {
                arg0->unk7F = 11;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                D_80143164 = 0;
            }
        }
        break;
    case 7:
        d = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
        if (d == 0x1B) {
            Obj_PlaySE_80055424(arg0, 0x1A);
        } else if (d == 0x10 || d == 0x11) {
            func_8013E560(arg0);
        }
        if (func_8013E768(arg0) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E7EC(arg0);
        }
        break;
    case 8:
        func_8013E560(arg0);
        if (func_8013E768(arg0) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (arg0->unk7F == 5) {
                arg0->unk7F = 6;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                D_80143164 = 1;
            } else {
                func_8013E7EC(arg0);
            }
        }
        break;
    case 6:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        arg0->unk5E = 1;
        break;
    }
}
