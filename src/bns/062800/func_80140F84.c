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
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    char pad78[0x7F - 0x78];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Entry *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    char pad96[0x98 - 0x96];
    s16 unk98;
    char pad9A[0xC8 - 0x9A];
    u8 unkC8;
    u8 unkC9;
    char padCA;
    s8 unkCB;
    char padCC[0xE0 - 0xCC];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
extern s32 D_80145D20;
extern s32 D_80145D24;
extern s32 D_80145D28;
extern s32 D_80145D38;
extern u8 D_800B1DB0[];

extern void func_80140A18(Actor *);
extern void func_80058154(Actor *, s16);
extern s32 func_80055390(Actor *, s32);
extern void func_801402D8(Actor *);
extern void func_801401F8(Actor *);
extern void func_800570F4(Actor *, s32);
extern void func_80140EE0(Actor *);
extern void func_80140B40(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_80140C54(Actor *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80140088(Actor *, s32);
extern void func_80051DEC(Actor *);
extern s32 func_80140358(Actor *);
extern void func_800555F8(Actor *, s32);
extern void func_801409AC(Actor *, s32);
extern void func_8014095C(Actor *, s32, s32);
extern s32 func_80140244(Actor *);
extern void func_8005698C(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013D54C(s32, s32, s32, s32, s32);
extern void func_80140554(Actor *);
extern void func_80052058(Actor *, s32);
extern void func_801403FC(Actor *);
extern void func_8014006C(Actor *);
extern void func_801403C0(Actor *);
extern void func_800553EC(Actor *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern void func_80140F5C();
extern void func_80051EB8(Actor *, s32);
extern void func_80140778(Actor *);

void func_80140F84(Actor *arg0) {
    Vec3s v;
    s32 i;
    s32 t;
    s32 p;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_80140A18(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        if (func_80055390(arg0, 0) != 0) {
            arg0->unk98 = 0;
            arg0->unk94 = 0;
        }
        return;
    }
    func_801402D8(arg0);
    func_801401F8(arg0);
    switch (arg0->unk80) {
    case 1:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        func_80140EE0(arg0);
        break;
    case 11:
        func_80140B40(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 10;
            arg0->unk7F = 6;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->unkC8 = 0xFF;
            arg0->unkE0 |= 0x4000000;
            func_80140C54(arg0);
            D_80145D20 = 0;
            Sound_PlaySE_800878D0(8);
        }
        break;
    case 10:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk0);
        func_80140C54(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80140088(arg0, 1);
            arg0->unkC8 = 15;
            arg0->unkE0 &= ~0x4000000;
            func_80051DEC(arg0);
            Sound_PlaySE_800878D0(0xC);
        }
        break;
    case 2:
        func_800555F8(arg0, func_80140358(arg0));
        func_801409AC(arg0, D_80145D24);
        func_8014095C(arg0, 0x17, 0x39);
        if (D_80145D24 != 0) {
            func_8014095C(arg0, 0x16, 0x38);
            arg0->unk5C++;
            if (arg0->unk88[arg0->unk7F].unk2 < arg0->unk5C) {
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
            t = D_80145D24;
            if (t == 1) {
                arg0->unk80 = 5;
                arg0->unk7F = 2;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                D_80145D38 = t;
                Sound_PlaySE_800878D0(9);
            }
        } else if (arg0->unkC9 == 0 || --arg0->unkC9 == 0) {
            func_80140088(arg0, arg0->unk5C == arg0->unk88[arg0->unk7F].unk2);
        }
        func_80140244(arg0);
        break;
    case 5:
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
        }
        if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk0 + 0x30) {
            func_8005698C(arg0);
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            if (((D_800AE9D0 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
                if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk0 + 0x18) {
                    p = arg0->unk74;
                    func_8013D54C(2, arg0->unkCB, p, p, 0);
                }
            }
            func_80140554(arg0);
        } else if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x30) {
            func_80052058(arg0, 0x1E);
        }
        func_801403FC(arg0);
        if (func_80140244(arg0) == 0) {
            func_8014095C(arg0, 0x3B, 0x62);
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                func_8014006C(arg0);
            }
        }
        break;
    case 7:
        if (arg0->unk7F == 0) {
            func_800555F8(arg0, func_80140358(arg0));
            func_801409AC(arg0, 0);
            func_8014095C(arg0, 0x17, 0x39);
        }
        if (D_80145D28 != 0 || func_80140244(arg0) == 0) {
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                if (arg0->unk7F == 0) {
                    arg0->unk7F = 6;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                } else {
                    arg0->unk80 = 3;
                    arg0->unk7F = 7;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                    Obj_Countdown_800558AC(arg0, 0x3C);
                    D_80145D28 = 0;
                }
            }
        }
        break;
    case 3:
        func_801403C0(arg0);
        D_80145D24 = 0xF0;
        D_80145D20 = 1;
        if (arg0->unk7F == 9) {
            func_800555F8(arg0, 0x14);
            func_801409AC(arg0, 0);
            arg0->unk5C++;
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk2;
                func_8014095C(arg0, arg0->unk88[arg0->unk7F].unk2 - arg0->unk88[arg0->unk7F].unk0, 0);
            }
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            switch (arg0->unk7F) {
            case 7:
                arg0->unk7F = 8;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 8:
                arg0->unk7F = 9;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 9:
                func_8014006C(arg0);
                Obj_Countdown_800558AC(arg0, 0x78);
                D_80145D20 = 0;
                break;
            }
        }
        break;
    case 8:
        func_80140244(arg0);
        if (D_80145D24 != 0) {
            D_80145D24 = 0x1F;
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8014006C(arg0);
            Obj_Countdown_800558AC(arg0, 0x78);
            D_80145D20 = 0;
            if (D_80145D24 != 0) {
                D_80145D24 = 0;
                func_80052058(arg0, 0x1E);
            }
        }
        break;
    case 9:
        arg0->unk5C++;
        func_8014095C(arg0, 0x12, 1);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_80140088(arg0, 1);
        }
        break;
    case 4:
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x30) {
            func_800553EC(arg0, 2);
            Sound_PlaySE_800878D0(0x79);
            for (i = 0; i < 36; i++) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.x = arg0->unk24 + (((D_800AE9D0 >> 8) - 0x80) * 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.y = arg0->unk28 - (D_800AE9D0 >> 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.z = arg0->unk2C + (((D_800AE9D0 >> 8) - 0x80) * 8);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->unk24;
            v.y = arg0->unk28 - 0x20;
            v.z = arg0->unk2C;
            func_800702E4(&v, D_800B1DB0, 1, 0, 0);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_80140F5C();
            func_80051EB8(arg0, 1);
        }
        break;
    }
    func_80140778(arg0);
}
