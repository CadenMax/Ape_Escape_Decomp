#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

typedef struct Obj {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[2];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    u8 pad48[0x5C - 0x48];
    u16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
    u8 pad66[0x7E - 0x66];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    Range *unk88;
    u8 pad8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad90[0x96 - 0x90];
    u16 unk96;
    u8 pad98[0x9C - 0x98];
    s16 unk9C;
    u8 pad9E[0xA8 - 0x9E];
    u16 unkA8;
    u8 padAA[0xB0 - 0xAA];
    s16 unkB0;
    u8 padB2[2];
    s32 unkB4;
    u8 padB8[0xC9 - 0xB8];
    u8 unkC9;
    u8 padCA[0xE0 - 0xCA];
    u32 unkE0;
} Obj;

extern s8 D_800E78AC;

extern void func_8005339C();
extern void func_80058154(Obj *, s16);
extern void func_80053508(Obj *);
extern void func_80053460(Obj *);
extern void func_80053324(Obj *);
extern void func_80053284(Obj *);
extern void func_80053174(Obj *);
extern void func_80053008(Obj *);
extern void func_80052E1C(Obj *);
extern void func_80052EF4(Obj *);
extern void func_80052D90(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_80056DE4(Obj *, s32, s32, s32);
extern s16 func_80056C78(Obj *, s32, s32, s32);
extern void func_80056148(Obj *, s32);
extern void func_80056364(Obj *, s32);
extern void func_8005698C(Obj *);
extern s32 func_800564AC(Obj *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_8005327C(Obj *, s32);
extern void func_800530F0(Obj *);
extern void func_800570F4(Obj *, s32);
extern s32 func_8005830C(Obj *, s32);
extern void func_80051E54(Obj *);
extern s32 func_80058240(Obj *, s32, s32, s32, s32, s32, s32);
extern s32 func_800572EC(Obj *);
extern void func_80051DEC(Obj *);
extern void func_80057524(Obj *, s32, s32, s32, s32);
extern void func_80056220(Obj *, s32);
extern void func_80055480(Obj *);
extern void func_80051F3C(Obj *);

void func_80053570(Obj *p) {
    s32 v;
    Range *r;
    s32 a;

    if (!((p->unkE0 >> 3) & 1)) {
        func_8005339C();
        p->unkE0 |= 8;
    }
    func_80058154(p, p->unk44);
    func_80053508(p);
    func_80053460(p);
    switch (p->unk80) {
    case 1:
        func_80053324(p);
        goto common;
    case 2:
        func_80053174(p);
        break;
    case 3:
        func_80053008(p);
        func_80052E1C(p);
        break;
    case 4:
        func_80052EF4(p);
        p->unkB0 = 0x5B;
        break;
    case 5:
        func_80052D90(p);
        if (Obj_Countdown_800558AC(p, -1) != 0) {
            break;
        }
    common:
        func_80053284(p);
        break;
    case 6:
        v = D_800E78AC;
        if (v != 0) {
            v = -v;
        } else {
            v = -0x1E;
        }
        func_80056DE4(p, 0, 0, v);
        if (!(*(u16 *)((u8 *)p + 0xE2) & 1)) {
            p->unk24 -= (p->unk60 * ((s16)p->unkA8 >> 3)) >> 12;
            p->unk2C -= (p->unk64 * ((s16)p->unkA8 >> 3)) >> 12;
            p->unk28 = func_80056C78(p, 0, 0, 0);
        } else {
            p->unk80 = 7;
        }
        if (p->unkC9 != 0) {
            p->unkC9--;
        }
        break;
    case 7:
        func_80056148(p, 8);
        func_80056364(p, 0x40);
        if (Obj_Countdown_800558AC(p, -1) == 0) {
            p->unkB0 = 0x5B;
            p->unk80 = 1;
        }
        break;
    case 10:
        func_8005698C(p);
        if (func_800564AC(p) != 0) {
            p->unk8F++;
            Obj_PlaySE_80055424(p, 0x45);
            if (p->unk8F < 2) {
                func_8005327C(p, -0x34);
            } else {
                func_800530F0(p);
            }
        }
        p->unk96 += 10;
        break;
    case 11:
        func_800570F4(p, p->unk88[p->unk7F].unk2);
        if (func_8005830C(p, 0) == 6) {
            p->unkE0 |= 1;
            func_80051E54(p);
        }
        if (!(p->unkE0 & 1)) {
            p->unkB4 = func_80058240(p, 0x5F, p->unk1C, p->unk1E, p->unk20, 1, 0x202);
        }
        if (func_800572EC(p) != 0) {
            r = p->unk88;
            p->unk80 = 12;
            p->unk7F = 3;
            a = r[3].unk0;
            p->unkB0 = 0x5B;
            p->unkE0 &= ~1;
            p->unkA8 = 0x50;
            p->unk5C = a;
            p->unkE0 &= ~0x10000;
            func_80051DEC(p);
            Obj_PlaySE_80055424(p, 0x45);
            func_80057524(p, 4, 0, 0, 0);
            p->unk44 = 0x5A;
            p->unk46 = 0xE4;
        }
        break;
    case 12:
        if (!(*(u16 *)((u8 *)p + 0xE2) & 1)) {
            func_80056DE4(p, 0, 0, 2);
            func_80056220(p, (s16)p->unkA8 >> 3);
            func_80055480(p);
        }
        if (p->unk5C >= p->unk88[p->unk7F].unk2) {
            func_80052EF4(p);
        }
        break;
    }
    if (p->unk7E == 0x49 && p->unk80 != 11 && p->unk9C + 0x266 < p->unk28) {
        func_80051F3C(p);
    }
}
