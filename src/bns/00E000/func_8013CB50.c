#include "ctx.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct Elem {
    u8 unk00[0x18];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C[0x5C - 0x1C];
    u8 unk5C[0x70 - 0x5C];
    u8 unk70[0x4078 - 0x70];
} Elem;

typedef struct Main {
    s32 unk00;
    u8 unk04[8];
    s32 unk0C;
    Elem elems[2];
    u8 unk8100[0x28];
    s16 unk8128;
} Main;

extern s32 D_8013F2B0, D_8013F2B8;
extern void func_80095E24(void);
extern void func_8013D784(void);
extern void func_80141A40(void *);
extern Main D_800EC410;
extern Unk8 D_8013EF10;
extern s16 D_8013AF7E;
extern s16 D_8013AF8E;
extern s16 D_8013AF90;

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 func_8013A64C(void);
extern void func_8014019C(void);
extern s32 func_80139F20(void);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

extern void func_8013D1BC(void);
extern s32 func_8013D238(void);
extern void func_80141B30(void);
extern void func_80141AE4(void);
extern void func_80010000(s32, s32);

s32 func_8013CB50(void) {
    Unk8 sp10;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    Elem *p;

    sp10 = D_8013EF10;


    D_800EC410.elems[1].unk18 = 1;
    D_800EC410.elems[0].unk18 = 1;
    i = 0;
    p = &D_800EC410.elems[i];
    p->unk19 = 0;
    p->unk1A = 0;
    p->unk1B = 0;
    i = 1;
    p = &D_800EC410.elems[i];
    p->unk19 = 0;
    p->unk1A = 0;
    p->unk1B = 0;

    D_800EC410.unk0C = 0;
    func_8013D1BC();
    func_80141A40(func_8013D784);
    D_8013AF90 = 0x1E;
    D_8013AF8E = 0;
    D_8013F2B8 = 0;

    while (1) {
        func_80013254(2);
        func_8005DF78();
        if (func_8013A64C() < 0) {
            break;
        }
        if (func_8013D238() != 0) {
            /* Repeated stores preserve GCC loop-invariant scheduling. */
            D_8013AF8E = 2;
            D_8013AF8E = 2;
            D_8013AF8E = 2;
        }
        func_80141B30();
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    func_80141AE4();
    func_80010000(9, 0);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    func_80095E24();
    D_8013F2B0 = 0;
    return 0;
}
