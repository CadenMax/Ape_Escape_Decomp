#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x14];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ u8 pad46[0xA];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 pad54[8];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[2];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ u8 pad62[2];
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0x19];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 pad81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 pad83[5];
    /* 0x88 */ Entry *unk88;
    /* 0x8C */ u8 pad8C[8];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ u8 padA0[6];
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ u8 padA8[6];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ u8 padB2[2];
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ u8 padB8[0x11];
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ u8 padCA[5];
    /* 0xCF */ u8 unkCF;
    /* 0xD0 */ u8 padD0[0x10];
    /* 0xE0 */ u32 unkE0;
} Actor;

typedef struct Player {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

typedef struct GameState {
    u32 unk0;
    u8 pad4[0x8154];
    u16 unk8158;
} GameState;

extern Player D_800EC2A0_player;
extern GameState D_800EC410;

extern void func_8013FA24(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_80051EB8(Actor *, s32);
extern void func_8013F010(Actor *);
extern void func_80055480(Actor *);
extern s32 func_8005656C(Actor *, s32, s32, s32, s32);
extern void func_8013F724(Actor *, s32);
extern s32 func_8013F760(Actor *, s32);
extern void func_8013EEA8(Actor *);
extern void func_8013ED7C(Actor *);
extern void func_80055C20(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_800553EC(Actor *, s32);
extern s32 func_80055390(Actor *, s32);
extern s32 func_8013F9C0(Actor *, s32);
extern void func_80055AC0(Actor *, s32, s32, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8005698C(Actor *);
extern void func_8013EB94(Actor *, s32);
extern void func_8013EE38(Actor *, s32);
extern void func_8013ED10(Actor *, s16);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void func_8013E9D8(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8013E884(Actor *);
extern void func_800570F4(Actor *, s32);
extern void func_8013E8C4(Actor *);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_80052058(Actor *, s32);
extern void func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);
extern void func_8013E908(Actor *);
extern s32 func_8005830C(Actor *, s32);
extern s32 func_8013F80C(Actor *);
extern void func_8013F860(Actor *);
extern void func_8013EADC(Actor *);
extern void func_8013E674(Actor *);
extern void func_8013EF34(Actor *);
extern void func_8013F3A4(Actor *);
extern void func_8013F4B4(Actor *);

void func_8013FB34(Actor *a) {
    s32 t;
    s32 y;
    s32 d;
    s32 m;
    u16 u0;

    if (((a->unkE0 >> 3) & 1) == 0) {
        func_8013FA24(a);
        a->unk80 = 1;
        a->unk7F = 9;
        a->unk5C = a->unk88[9].unk0;
        a->unkE0 |= 8;
    }
    func_80058154(a, a->unk44);
    if (a->unkCF == 4) {
        func_80051EB8(a, 1);
        return;
    }
    if (a->unk82 != 0) {
        func_8013F010(a);
        return;
    }
    switch (a->unk80) {
    case 1:
        func_80055480(a);
        if (func_8005656C(a, a->unk9A, a->unk28, a->unk9E, a->unkA6) == 0 && D_800EC2A0_player.unk28 - a->unk28 < 0xC8) {
            a->unk80 = 2;
            a->unk7F = 9;
            a->unk5C = a->unk88[9].unk0;
            func_8013F724(a, 0x55);
            a->unkE0 &= ~1;
        }
        break;
    case 2:
        if (func_8013F760(a, -0xA) != 0) {
            a->unk80 = 3;
            a->unk7F = 0xA;
            a->unk5C = a->unk88[0xA].unk0;
            a->unkE0 &= ~1;
        } else {
            func_8013EEA8(a);
        }
        break;
    case 3:
        func_8013ED7C(a);
        func_80055C20(a, 8);
        func_80055480(a);
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 4;
            a->unk7F = 0;
            a->unk5C = a->unk88[0].unk0;
        }
        break;
    case 4:
        if ((a->unk5C - a->unk88[a->unk7F].unk0) % ((a->unk88[a->unk7F].unk2 - a->unk88[a->unk7F].unk0) / 2) == 2) {
            Obj_PlaySE_80055424(a, 0xA9);
            func_800553EC(a, 0);
        }
        if (func_80055390(a, -0x64) != 0) {
            if (func_8013F9C0(a, 0) != 0) {
                func_80055AC0(a, a->unk9A, a->unk9E, 8);
            } else {
                a->unk80 = 0x17;
                a->unk7F = 0xA;
                a->unk5C = a->unk88[0xA].unk2 - 1;
                a->unkB0 = 0x5B;
            }
        } else {
            func_80055C20(a, 8);
            if (func_800567D8(a, 0xB4, 0, 0) != 0) {
                if (func_8005656C(a, a->unk24, a->unk28, a->unk2C, 0x400) != 0) {
                    a->unk80 = 0x13;
                    a->unk7F = 0xA;
                    a->unk5C = a->unk88[0xA].unk2 - 1;
                    a->unkB0 = 0x5B;
                    Obj_Countdown_800558AC(a, 0x3C);
                } else if (func_800567D8(a, 0x78, 0x804, 0x200) != 0) {
                    a->unk80 = 9;
                    a->unk7F = 6;
                    a->unkAE = 0;
                    a->unkE0 &= ~1;
                    a->unk5C = a->unk88[6].unk0;
                    Obj_PlaySE_80055424(a, 0x53);
                }
            }
        }
        func_80055480(a);
        break;
    case 19:
        if (a->unk7F == 0xA) {
            func_8005698C(a);
            a->unk5C -= 3;
            if (a->unk5C < a->unk88[a->unk7F].unk0 + 0x14) {
                a->unk7F = 9;
                a->unk5C = a->unk88[9].unk0;
                Obj_PlaySE_80055424(a, 0x37);
            }
        } else {
            if (a->unkC9 >= 0x15) {
                func_8005698C(a);
            }
            if (Obj_Countdown_800558AC(a, -1) == 0) {
                a->unk80 = 0x11;
                func_8013F724(a, 0x82);
                a->unkAE = 0;
            }
        }
        break;
    case 17:
        if (func_80055390(a, 0) != 0 || func_8013F760(a, -0x1E) != 0) {
            a->unk80 = 0x12;
            a->unk44 = 0xC8;
            Obj_Countdown_800558AC(a, 0x5A);
        }
        break;
    case 18:
        switch (a->unk7F) {
        case 9:
            func_8013ED7C(a);
            if (Obj_Countdown_800558AC(a, -1) == 0) {
                if (func_8013F9C0(a, 0) != 0) {
                    a->unk7F = 0xA;
                    a->unk5C = a->unk88[0xA].unk0;
                } else {
                    a->unk80 = 0x16;
                }
            }
            break;
        case 10:
            if (++a->unk5C >= a->unk88[a->unk7F].unk2) {
                a->unk80 = 0xC;
                a->unk7F = 3;
                a->unk5C = a->unk88[3].unk0;
                func_8013EB94(a, 2);
            }
            break;
        }
        break;
    case 23:
        func_8005698C(a);
        a->unk5C -= 3;
        if (a->unk5C < a->unk88[a->unk7F].unk0 + 0x14) {
            a->unk7F = 9;
            a->unk5C = a->unk88[9].unk0;
            a->unk80 = 0x16;
        }
        break;
    case 22:
        func_8005698C(a);
        switch (a->unk7F) {
        case 9:
            m = D_800EC410.unk0 % 60;
            if (func_8013F9C0(a, 0) != 0) {
                a->unk7F = 0xA;
                a->unk5C = a->unk88[0xA].unk0;
            } else if (func_8013F9C0(a, 0) == 0) {
                if (m == 0) {
                    func_8013EE38(a, 0x122);
                } else if (m < 0xA) {
                    func_8013ED10(a, m);
                }
            }
            break;
        case 10:
            if (a->unk5C >= a->unk88[a->unk7F].unk2) {
                a->unk80 = 4;
                a->unk7F = 0;
                a->unk5C = a->unk88[0].unk0;
            }
            break;
        }
        break;
    case 12:
        if (a->unk88[a->unk7F].unk2 - 5 < a->unk5C) {
            Obj_ApplyVelocity_80055510(a);
            func_8013E9D8(a);
            a->unk96 += 2;
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.unk24 - a->unk24, D_800EC2A0_player.unk2C - a->unk2C, 0, a->unkB0);
        }
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 0xE;
            a->unk7F = 4;
            a->unk5C = a->unk88[4].unk0;
            Obj_PlaySE_80055424(a, 0x8D);
            func_8013E884(a);
        }
        break;
    case 14:
        Obj_TurnToward_8005687C(a, D_800EC2A0_player.unk24 - a->unk24, D_800EC2A0_player.unk2C - a->unk2C, 0, a->unkB0);
        func_8013E9D8(a);
        Obj_ApplyVelocity_80055510(a);
        a->unk96 += 2;
        if (a->unk96 >= 0) {
            Obj_Countdown_800558AC(a, 0x2D);
            a->unk80 = 0xD;
            a->unk98 = 0;
            a->unk96 = 0;
            a->unk94 = 0;
        }
        break;
    case 13:
        func_800570F4(a, a->unk88[a->unk7F].unk2);
        if (a->unkC9 != 0) {
            func_8013E9D8(a);
            if (a->unkC9 >= 0xB) {
                Obj_TurnToward_8005687C(a, D_800EC2A0_player.unk24 - a->unk24, D_800EC2A0_player.unk2C - a->unk2C, 0, a->unkB0);
            } else if (a->unkC9 == 0xA) {
                func_8013EE38(a, 0x1A4);
            } else if (a->unkC9 >= 6) {
                func_8013ED10(a, 0xA - a->unkC9);
            }
        } else {
            func_8013E8C4(a);
        }
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->unk96 += 7;
            y = func_80056C78(a, 0, 0, 0);
            if (y < a->unk28 + a->unk96) {
                a->unk28 = y;
                a->unk80 = 8;
                a->unk7F = 5;
                a->unk5C = a->unk88[5].unk0;
                Obj_PlaySE_80055424(a, 0x95);
                func_800553EC(a, 0);
            } else {
                a->unk28 += a->unk96;
            }
        }
        break;
    case 20:
        func_80052058(a, 0x3F);
        func_8013EB94(a, 5);
        a->unk80 = 6;
        a->unk50 = 0;
        break;
    case 6:
        if (a->unk88[a->unk7F].unk2 - 5 < a->unk5C) {
            a->unk28 += a->unk96;
            a->unk96 += 5;
        }
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 7;
            a->unk7F = 4;
            a->unk5C = a->unk88[4].unk0;
            Obj_PlaySE_80055424(a, 0x8D);
            a->unk44 = 1;
        }
        break;
    case 7:
        func_80055AC0(a, a->unk9A, a->unk9E, 0x1E);
        Obj_ApplyVelocity_80055510(a);
        a->unk96 += 5;
        func_8005815C(a, 0xC8, a->unk24, a->unk28 - 0x15E, a->unk2C, 0x801, 0x201);
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 8;
            a->unk7F = 5;
            a->unk5C = a->unk88[5].unk0;
            Obj_PlaySE_80055424(a, 0x95);
            func_800553EC(a, 0);
            func_80055480(a);
            func_8013E908(a);
        }
        break;
    case 8:
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 4;
            a->unk7F = 0;
            a->unk5C = a->unk88[0].unk0;
            a->unk44 = 0xC8;
        }
        break;
    case 9:
        u0 = a->unk88[a->unk7F].unk0;
        if (a->unk5C > u0 + 0x14 && a->unk5C < u0 + 0x18) {
            if (a->unk5C == u0 + 0x15) {
                Obj_PlaySE_80055424(a, 0x6D);
            }
            a->unk44 = 1;
            if (func_8005830C(a, 0) == 6) {
                a->unkE0 |= 1;
            }
            a->unkB4 = func_8013F80C(a);
        } else if (a->unkE0 & 1) {
            func_8013F80C(a);
        }
        d = func_80056C78(a, a->unk94, 0, a->unk98);
        if ((a->unk28 - d >= 0 ? a->unk28 - d : -(a->unk28 - d)) < 0xC8) {
            func_80055480(a);
        }
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            if ((a->unkE0 & 1) && D_800EC410.unk8158 == 7) {
                a->unk80 = 0xA;
                a->unk7F = 7;
                a->unk5C = a->unk88[7].unk0;
                a->unkB0 = 0x5B;
            } else {
                a->unk80 = 4;
                a->unk7F = 0;
                a->unk5C = a->unk88[0].unk0 + 0x14;
                a->unk44 = 0xC8;
                a->unkB0 = 0x16;
            }
            a->unkE0 &= ~1;
        }
        break;
    case 10:
        Obj_TurnToward_8005687C(a, a->unk9A - a->unk24, a->unk9E - a->unk2C, 0, a->unkB0);
        func_8013F80C(a);
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk80 = 0xB;
            a->unk96 = 0;
            a->unk7F = 8;
            a->unk5C = a->unk88[8].unk0;
        }
        break;
    case 11:
        u0 = a->unk88[a->unk7F].unk0;
        if (a->unk5C < u0 + 0x14) {
            func_8013F80C(a);
        } else if (a->unk5C == u0 + 0x20) {
            func_8005815C(a, 0x12C, a->unk24 + ((a->unk60 * 25) >> 9), a->unk28 - 0x190, a->unk2C + ((a->unk64 * 25) >> 9), 0x801, 0x204);
        }
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            a->unk44 = 0xC8;
            a->unk80 = 4;
            a->unk7F = 0;
            a->unk5C = a->unk88[0].unk0;
        }
        break;
    case 15:
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            Obj_ApplyVelocity_80055510(a);
            func_8013E9D8(a);
            if (a->unk28 < a->unk9C - 0x400) {
                func_80055AC0(a, a->unk9A, a->unk9E, 0x50);
                a->unk80 = 0x10;
            }
        }
        break;
    case 16:
        func_800570F4(a, a->unk88[a->unk7F].unk2);
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->unk96 += 7;
            t = func_80056C78(a, 0, 0, 0);
            if (t < a->unk28 + a->unk96) {
                a->unk28 = t;
                a->unk80 = 8;
                a->unk7F = 5;
                a->unk5C = a->unk88[5].unk0;
                Obj_PlaySE_80055424(a, 0x95);
                func_800553EC(a, 0);
            } else {
                func_80055AC0(a, a->unk9A, a->unk9E, 0x50);
                Obj_ApplyVelocity_80055510(a);
            }
        }
        break;
    case 5:
        if (a->unkC9 < 0x14) {
            func_8013F860(a);
            if (a->unk88[a->unk7F].unk0 + 2 < a->unk5C) {
                a->unk5C = a->unk88[a->unk7F].unk0;
            }
        } else {
            a->unk5C--;
            if (a->unkC9 == 0x14) {
                a->unk7F = 2;
                a->unk5C = a->unk88[2].unk0;
            }
        }
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            func_8013EADC(a);
        }
        break;
    case 21:
        func_8013E674(a);
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            func_80051EB8(a, 1);
        }
        break;
    }
    func_8013EF34(a);
    func_8013F3A4(a);
    func_8013F4B4(a);
}
