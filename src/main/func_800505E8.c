#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x1E];
} Entry;

typedef struct {
    s32 *unk0;
    Entry *unk4;
    void *unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 pad15[3];
    u8 unk18;
    u8 pad19[6];
    u8 unk1F;
    u8 pad20[3];
    u8 unk23;
} Unk800E7890;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2;
    u8 unk3;
    u8 unk4;
    u8 pad5;
    s16 unk6;
} Unk800E7860;

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E;
    u8 pad7F[0xCB - 0x7F];
    u8 unkCB;
    u8 padCC[0xE0 - 0xCC];
    u32 unkE0;
} Obj;

typedef struct {
    s32 magic;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
} Hdr;

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[4];
    u8 unk8134;
    u8 pad8135[0x824C - 0x8135];
    Hdr *unk824C;
} Unk800EC410;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Unk800EC060;

extern Unk800EC060 D_800EC060;
extern Unk800EC410 D_800EC410;
extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800E7860 D_800E7860;
extern Obj D_800E6A20_zako[];
extern s8 D_800E7870[];
extern s16 D_800B4E10;
extern s16 D_800B4E12;
extern u32 D_800B8DC0[];
extern s32 D_800A5040;

extern void func_80057578(void);
extern void func_8005880C(void);
extern s32 func_800505A0(s32);
extern void func_800508D8(Obj *, Entry *, s32);
extern void func_800509C4(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(s32 *);
extern void func_80051EB8(Obj *, s32);

void func_800505E8(void) {
    s32 v;
    s32 w;
    s32 i;
    Hdr *hdr;
    Entry *e;
    Obj *o;
    Obj *o2;
    u32 bits;
    s32 idx;

    v = D_800EC060.unk28;
    if (v > 0x555) {
        v = 0x555;
    }
    D_800B4E10 = v;
    w = D_800EC060.unk28 + 0x177;
    if (w > 0xAAA) {
        w = 0xAAA;
    }
    D_800B4E12 = w;
    D_800E7890_zakoCtl.unk14 = 0;
    D_800E7890_zakoCtl.unk1F = 0;
    D_800E7890_zakoCtl.unk18 = 1;
    D_800E7890_zakoCtl.unk12 = 0;
    D_800E7890_zakoCtl.unk13 = 0;
    D_800E7890_zakoCtl.unkC = 0;
    D_800E7890_zakoCtl.unkE = 0;
    D_800E7890_zakoCtl.unk10 = 0;
    D_800E7890_zakoCtl.unk23 = 0;
    D_800E7860.unk0 = 0;
    D_800E7860.unk1 = 0;
    D_800E7860.unk4 = 0;
    D_800E7860.unk3 = 0;
    D_800E7860.unk6 = 0;
    func_80057578();
    for (i = 0; i < 16; i++) {
        D_800E6A20_zako[i].unkCB = i;
        D_800E6A20_zako[i].unkE0 &= ~0x10;
        D_800E7870[i] = -1;
    }
    func_8005880C();
    hdr = D_800EC410.unk824C;
    if (hdr->magic != 0x44455A2E) {
        return;
    }
    e = (Entry *)((u8 *)hdr + hdr->unk8);
    D_800E7890_zakoCtl.unkC = hdr->unk4;
    D_800E7890_zakoCtl.unkE = hdr->unk6;
    D_800E7890_zakoCtl.unk0 = (s32 *)hdr;
    D_800E7890_zakoCtl.unk4 = e;
    D_800E7890_zakoCtl.unk8 = (u8 *)hdr + hdr->unkC;
    *(u8 *)hdr = 0x78;
    o2 = D_800E6A20_zako;
    for (i = 0; i < D_800E7890_zakoCtl.unkC; i++) {
        if (e[i].unk0 < 0xB7 && func_800505A0(e[i].unk0) == 0) {
            func_800508D8(o2, &e[i], i);
            o2++;
            D_800E7890_zakoCtl.unk10++;
        }
    }
    if (D_800EC410.unk8134 == 0xD) {
        func_800509C4();
        return;
    }
    o = D_800E6A20_zako;
    idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
    if (idx >= 8) {
        func_800A3800(&D_800A5040);
        idx = 0;
    }
    bits = D_800B8DC0[idx];
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++, o++) {
        if ((bits & 1) && ((o->unkE0 >> 4) & 1) && o->unk7E != 0x4C) {
            func_80051EB8(o, 0);
        }
        do {
            bits >>= 1;
        } while (0);
    }
}
