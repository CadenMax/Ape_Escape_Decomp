#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

typedef struct {
    u8 pad0[0xC];
    u16 unkC;
    u8 pad1[0x32 - 0xE];
    u16 unk32;
    s16 unk34;
    s16 unk36;
} Entry;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Sub;

typedef struct {
    u8 pad0[0x12E];
    u16 unk12E;
    u16 unk130;
    u16 unk132;
    u8 unk134;
    u8 pad1[0x158 - 0x135];
    s16 unk158;
    u8 pad2[0x214 - 0x15A];
    Entry *unk214;
} Work;

typedef struct {
    u8 pad0[0x8000];
    Work w;
} Global;

extern Global D_800EC410;
extern Sub D_800E7940;
extern Pair D_800B4E70;
extern Pair D_801434C0;
extern Pair D_801434C4;
extern Pair D_801434C8;
extern s16 D_801434CC;
extern s16 D_801434CE;
extern s16 D_801434D0;
extern s16 D_801434D2;

extern s32 func_80088358(s32);
extern s32 func_80088590(s32, s32);
extern void func_801409E8(Entry *, s32 *, Sub *, Work *);

s32 func_8013FC00(s32 arg0) {
    s16 temp;

    if (D_800EC410.w.unk134 == 1) {
        D_801434C0.unk0 = -1;
        D_801434C0.unk2 = 0;
        D_801434C4.unk0 = -1;
        D_801434C4.unk2 = 0;
        D_800B4E70.unk0 = 0x1000;
        D_800B4E70.unk2 = 0x1000;
        D_800E7940.unk34 = 0;
        D_800E7940.unk38 = 0;
    } else {
        temp = func_80088358(0x50AD);
        D_801434C0.unk0 = temp;
        if (temp >= 0) {
            D_801434C0.unk2 = 1;
        } else {
            D_801434C0.unk2 = 0;
        }
        temp = func_80088358(0x50AE);
        D_801434C4.unk0 = temp;
        if (temp >= 0) {
            D_801434C4.unk2 = 1;
        } else {
            D_801434C4.unk2 = 0;
        }
    }
    D_801434C8.unk0 = -1;
    D_801434C8.unk2 = 0;
    if ((D_800EC410.w.unk12E == 0x49) || (D_800EC410.w.unk12E == 0x4A) ||
        ((D_800EC410.w.unk12E == 0x4B) && (D_800EC410.w.unk132 == 0))) {
        D_800EC410.w.unk158 = 2;
        if (D_801434C0.unk0 < 0) {
            D_801434C0.unk0 = func_80088590(0, 0x50AD);
            D_801434C0.unk2 = 1;
        }
        if (D_801434C4.unk0 < 0) {
            D_801434C4.unk0 = func_80088590(0, 0x50AE);
            D_801434C4.unk2 = 1;
        }
    }
    D_801434CC = 0;
    D_801434CE = 0;
    D_800EC410.w.unk214[arg0].unk32 = D_800EC410.w.unk214[arg0].unkC;
    D_801434D0 = 0;
    D_800EC410.w.unk214[arg0].unk34 = 0;
    D_801434D2 = 0;
    D_800EC410.w.unk214[arg0].unk36 = 0;
    D_800E7940.unk0 = 0;
    D_800E7940.unk8 = 0;
    D_800E7940.unk4 = 0;
    D_800E7940.unkC = 0;
    D_800E7940.unk14 = 0;
    D_800E7940.unk10 = 0;
    D_800E7940.unk18 = 0;
    D_800E7940.unk2C = 0;
    D_800E7940.unk30 = 0xFFFF;
    D_800E7940.unk1C = -1;
    func_801409E8(&D_800EC410.w.unk214[arg0], &D_800E7940.unk20, &D_800E7940, &D_800EC410.w);
    return 0;
}
