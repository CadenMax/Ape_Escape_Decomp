#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x50 - 0x4C];
    u32 unk50;
    char pad54[0x5C - 0x54];
    u16 unk5C;
    char pad5E[0x60 - 0x5E];
    s16 unk60;
    char pad62[0x64 - 0x62];
    s16 unk64;
    char pad66[0x74 - 0x66];
    s32 unk74;
    char pad78[0x7C - 0x78];
    s8 unk7C;
    char pad7D[0x7F - 0x7D];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
    char padA8[0xB0 - 0xA8];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Actor;

extern u32 D_800EC410;
extern u16 D_800EC2FE_playerState;
extern u8 D_800B4E48[];
extern u8 D_80141158[];
extern u8 D_800B1CB4[];
extern u8 D_80141150[];

extern void func_8013DD5C(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013D7AC(Actor *, s32);
extern s32 func_8008850C(s32, s32, void *);
extern s32 func_80057084(Actor *, s32);
extern void func_800881F8(s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013DD04(Actor *, s32, s32);
extern void func_80055C20(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 func_8013DA9C(Actor *);
extern s32 func_8013D100(Actor *);
extern void func_8013D578(Actor *);
extern void func_8005698C(Actor *);
extern void func_8013D9EC(Actor *, s32);
extern void func_80058240(Actor *, s32, s16, s16, s16, s32, s32);
extern void func_80070310(void *, void *);
extern void Effect_Spawn_80069918(s32, void *);
extern void func_800702E4(void *, void *, s32, s32, void *);
extern void func_8013DB2C(Actor *);
extern void func_8013D5BC(Actor *);
extern void func_8013D4B8(Actor *);
extern s32 func_8013D520(Actor *);
extern void func_80055AC0(Actor *, s16, s16, s32);
extern s32 func_80056E9C(s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013D904(Actor *);
extern void Effect_SpawnFrom_8006974C(s32, Vec3s *, void *, s32);

void func_8013DE5C(Actor *arg0) {
    Vec3s v;
    s32 d;
    s32 r;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013DD5C(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk7F == 2) {
        arg0->unkB0 = 0x2D;
    } else {
        arg0->unkB0 = 0x16;
    }
    func_8013D7AC(arg0, arg0->unk74);
    switch (arg0->unk80) {
    case 1:
        if (arg0->unk7C == -1) {
            arg0->unk7C = func_8008850C(0x70B3, 0x1000, &arg0->unk24);
        }
        if (func_80057084(arg0, arg0->unkA6) != 0) {
            arg0->unk80 = 2;
            arg0->unk7F = 5;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            if (arg0->unk7C != -1) {
                func_800881F8(arg0->unk7C);
            }
            arg0->unk7C = -1;
            Obj_PlaySE_80055424(arg0, 0xB4);
        }
        break;
    case 2:
        arg0->unk5C++;
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 3:
        func_8013DD04(arg0, 0x10, 0x38);
        func_80055C20(arg0, 5);
        Obj_ApplyVelocity_80055510(arg0);
        if (func_8013DA9C(arg0) == 0 && func_8013D100(arg0) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (func_80057084(arg0, 0x600) != 0) {
                arg0->unk80 = 18;
                arg0->unk7F = 15;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
            func_8013D578(arg0);
        }
        break;
    case 18:
        func_80055C20(arg0, 5);
        Obj_ApplyVelocity_80055510(arg0);
        if (func_8013DA9C(arg0) == 0 && func_8013D100(arg0) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 4;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 4:
        func_8013DD04(arg0, 9, 0x10);
        func_80055C20(arg0, 0x1E);
        Obj_ApplyVelocity_80055510(arg0);
        func_8013DA9C(arg0);
        func_8013D100(arg0);
        func_8013D578(arg0);
        break;
    case 5:
        func_8005698C(arg0);
        if (func_8013D100(arg0) == 0) {
            if (arg0->unk7F != 3) {
                func_8013D9EC(arg0, 3);
            } else {
                d = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
                if (d == 20 || d == 33) {
                    Obj_PlaySE_80055424(arg0, 0x6D);
                }
                if (d == 24 || d == 37) {
                    func_80058240(arg0, 200, arg0->unk24 + ((arg0->unk60 * 125) >> 10), arg0->unk28 - arg0->unk46 / 2,
                                  arg0->unk2C + ((arg0->unk64 * 125) >> 10), arg0->unk48, arg0->unk4A);
                }
                if ((d == 25 || d == 38) && (arg0->unk50 >> 28) == 6 && (D_800EC2FE_playerState < 0x1D0 || D_800EC2FE_playerState > 0x210)) {
                    func_80070310(D_800B4E48, D_80141158);
                    Effect_Spawn_80069918(0x112, D_800B4E48);
                    func_800702E4(D_800B4E48, D_800B1CB4, 1, 0, &arg0->unk60);
                }
                if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                    arg0->unk80 = 14;
                    arg0->unk7F = 1;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                }
            }
        }
        break;
    case 14:
        if (func_8013D100(arg0) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 6:
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2 && arg0->unk7F != 7) {
            arg0->unk7F = 7;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        func_8013DB2C(arg0);
        break;
    case 7:
        func_8013D5BC(arg0);
        break;
    case 8:
        func_8013D4B8(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk44 = 0x118;
            arg0->unk80 = 9;
            arg0->unk7F = 10;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 9:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 10;
            arg0->unk7F = 9;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 10:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 11:
        if (arg0->unk7F == 0) {
            func_8013DD04(arg0, 0x10, 0x38);
            if (func_8013D520(arg0) == 0) {
                arg0->unk80 = 18;
                arg0->unk7F = 15;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            } else {
                func_80055AC0(arg0, arg0->unk9A, arg0->unk9E, 5);
            }
        } else {
            func_80055AC0(arg0, arg0->unk9A, arg0->unk9E, 0x1E);
        }
        Obj_ApplyVelocity_80055510(arg0);
        if (func_80056E9C(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C, 200) != 0) {
            arg0->unk80 = 20;
        }
        func_8013D100(arg0);
        break;
    case 20:
        Obj_ApplyVelocity_80055510(arg0);
        func_8013D100(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (func_8013D520(arg0) != 0) {
                arg0->unk80 = 19;
                arg0->unk7F = 5;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk2 - 1;
            } else {
                arg0->unk80 = 3;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
        }
        break;
    case 19:
        arg0->unk5C -= 2;
        if (arg0->unk5C <= arg0->unk88[arg0->unk7F].unk0) {
            arg0->unk80 = 1;
            arg0->unk7F = 4;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 12:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk44 = 0x118;
            arg0->unk80 = 13;
            arg0->unk7F = 12;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, 0x78);
        }
        break;
    case 13:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 17;
            arg0->unk7F = 13;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unk81 = 3;
            Obj_PlaySE_80055424(arg0, 0xB4);
        }
        break;
    case 17:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 9;
            arg0->unk7F = 10;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    }
    func_8013D904(arg0);
    if (arg0->unk7F == 12 || arg0->unk7F == 8) {
        r = D_800EC410 & 3;
        v.x = arg0->unk24 + arg0->unk60 / 16;
        v.y = arg0->unk28 - 0x1B8;
        v.z = arg0->unk2C + arg0->unk64 / 16;
        if (r == 0) {
            Effect_SpawnFrom_8006974C(200, &v, D_80141150, 0);
        } else if (r == 2) {
            Effect_SpawnFrom_8006974C(201, &v, D_80141150, 0);
        }
    }
}
