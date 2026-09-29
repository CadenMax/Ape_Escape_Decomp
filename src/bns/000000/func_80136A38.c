#include "ctx.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef struct Unk4 {
    u8 unk0[4];
} Unk4;

typedef struct Struct800EC060 {
    u8 unk0[0x1C];
    Unk4 unk1C;
    Unk4 unk20;
    s32 unk24;
    s32 unk28;
} Struct800EC060;

typedef struct {
    u8 pad0[0x4084];
    void *unk4084;
    u8 pad1[0x80FC - 0x4088];
    void *unk80FC;
    u8 pad2[0x8162 - 0x8100];
    u16 unk8162;
} Gfx;

extern Gfx D_800EC410;
extern Struct800EC060 D_800EC060;
extern CdlLOC D_8013C1C0;
extern s32 D_8013C218;
extern s32 D_8013C4F8;
extern s32 D_8013C4FC;
extern s32 D_8013C500;
extern s32 D_8013C504;
extern Unk4 D_8013C508;
extern Unk4 D_8013C50C;

extern void func_80026A70(void);
extern s32 func_80025D84(CdlLOC *);
extern void func_80025C80(s32, CdlLOC *);
extern void func_801364A8(CdlLOC *, CdlLOC *, s32, s32);
extern void func_80086320(s32);
extern void func_80136ED0(s32);
extern s32 func_800240AC(s32, s32, s32);
extern void func_80137050(s32);
extern void func_80139E2C(void);
extern void Mem_Sfree_8008C144(s32);
extern void func_8002E7E0(s32);
extern void func_8002FB10(s32);
extern void func_8013AAE0(void);
extern void func_8013BAF0(s32);
extern void func_800286EC(s32);

void func_80136A38(s32 arg0) {
    CdlLOC a;
    CdlLOC b;
    s32 base;
    Struct800EC060 *p;

    func_80026A70();
    if (D_800EC410.unk8162 == 6 && arg0 == 0) {
        base = func_80025D84(&D_8013C1C0);
        a.minute = 0;
        a.second = 0x25;
        a.sector = 0x33;
        func_80025C80(base + func_80025D84(&a), &a);
        b.minute = 2;
        b.second = 0x42;
        b.sector = 0x33;
        func_80025C80(base + func_80025D84(&b), &b);
        func_801364A8(&a, &b, 1, 0);
    }
    func_80086320(2);
    func_80136ED0(0);
    while (func_800240AC(9, 0, 0) == 0) {
    }
    func_80136ED0(0);
    while (func_800240AC(9, 0, 0) == 0) {
    }
    func_80137050(arg0);
    func_80139E2C();
    Mem_Sfree_8008C144(D_8013C218);
    D_8013C218 = 0;
    func_8002E7E0(D_8013C4F8);
    func_8002FB10(D_8013C4FC);
    D_800EC410.unk4084 = (void *)0x801A8000;
    D_800EC410.unk80FC = (void *)0x801C1000;
    p = &D_800EC060;
    p->unk24 = D_8013C500;
    p->unk28 = D_8013C504;
    p->unk20 = D_8013C508;
    p->unk1C = D_8013C50C;
    func_8013AAE0();
    func_8013BAF0(1);
    func_800286EC(0);
}
