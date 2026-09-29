#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

typedef struct Obj {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x5C - 0x2C];
    u16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    u16 unk70;
    u8 pad72[0x7E - 0x72];
    u8 unk7E;
    u8 unk7F;
    u8 pad80[2];
    u8 unk82;
    u8 pad83[0x88 - 0x83];
    Range *unk88;
    u8 pad8C[0x9C - 0x8C];
    s16 unk9C;
    u8 pad9E[0xAC - 0x9E];
    s16 unkAC;
    s16 unkAE;
    u8 padB0[2];
    s16 unkB2;
    u8 padB4[0xE0 - 0xB4];
    u32 flags;
} Obj;

typedef struct {
    u8 pad0[0x10];
    s16 count;
} Unk800E7890;

typedef struct {
    u8 pad0[0x298];
    u16 unk298;
} Unk800F4410;

extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800F4410 D_800F4410;
extern Obj D_800E6A20_zako[];
extern u8 D_800E7860;
extern void (*D_800AF654[])(void);
extern void (*D_800AF430[])(Obj *);

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void func_80052BE8(Obj *);
extern s16 func_80052A44(Obj *);
extern void func_80052900(Obj *);
extern void func_8013F660(Obj *);
extern void func_80051F3C(Obj *);
extern void func_8005762C(void);
extern void func_80058974(void);

// Updates every active enemy in D_800E6A20_zako (count in D_800E7890_zakoCtl):
// animation frame, turning, then its AI (func_80052BE8 / func_80052A44).
void Zako_UpdateAll_800511C4(void) {
    Obj *p;
    s32 i;
    s32 t;

    i = 0;
    D_800AF654[D_800E7860]();
    for (; i < D_800E7890_zakoCtl.count; i++) {
        p = &D_800E6A20_zako[i];
        if (!((p->flags >> 4) & 1)) {
            continue;
        }
        if (p->unk70 != 0xFFFF) {
            D_800F4410.unk298 = p->unk70;
        }
        p->flags &= ~0x100;
        p->unk5C++;
        if (p->unk88[p->unk7F].unk2 < p->unk5C) {
            p->unk5C = p->unk88[p->unk7F].unk0;
        }
        if (p->unkAE != 0) {
            p->unkAE--;
            t = p->unkB2 + 0x1000;
            p->unkAC = (p->unkAC + t) % 0x1000;
            p->unk60 = func_8002FC40(p->unkAC);
            p->unk64 = func_8002FB70(p->unkAC);
        }
        func_80052BE8(p);
        if (func_80052A44(p) == 2) {
            func_80052900(p);
            continue;
        }
        if (!((p->flags >> 18) & 1) && p->unk9C + 0x800 < p->unk28) {
            if (p->unk7E == 0x3F) {
                func_8013F660(p);
            } else {
                func_80051F3C(p);
            }
            continue;
        }
        if (p->unk82 == 0 || ((p->flags >> 21) & 1)) {
            D_800AF430[p->unk7E](p);
        }
    }
    func_8005762C();
    func_80058974();
}
