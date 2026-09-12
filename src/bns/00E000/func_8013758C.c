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

extern s16 D_8013AF7A, D_8013AF78, D_8013AF7C, D_8013AF88, D_8013AF8A;
extern void func_80137DC0(s32);
extern void func_801382B4(void);
extern void func_80141A40(void (*)(void));
extern s32 func_80137E34(void);
extern Main D_800EC410;
extern Unk8 D_8013A9EC;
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

extern void func_8013730C(void);
extern s32 func_80137454(void);
extern void func_80141B30(void);
extern void func_80141AE4(void);
extern void func_80010000(s32, s32);

s32 func_8013758C(s32 arg0) {
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    Elem *p;

    func_8005D00C();
    func_80028370(1);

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

    D_8013AF7A = 0;
    D_8013AF78 = 5;
    D_8013AF7C = 0;
    D_8013AF88 = 0;
    D_800EC410.unk0C = 0;
    D_8013AF8A = 0;
    func_80137DC0(0);
    func_80141A40(func_801382B4);
    D_8013AF8E = 0;
    D_8013AF90 = 0x1E;

    while (1) {
        func_80013254(2);
        func_8005DF78();
        if (func_8013A64C() < 0) {
            break;
        }
        temp = func_80137E34();
        if (temp < 0) {
            switch (temp) {
            case -4:
                if (arg0 < 0) var_s2 = 3;
                else if (arg0 == 0x23) var_s2 = 0x23;
                else var_s2 = 0x15;
                break;
            case -1:
                if (arg0 < 0) var_s2 = 0xD;
                else if (arg0 == 0x23) var_s2 = 0;
                else var_s2 = 0x15;
                break;
            case -2: var_s2 = 3; break;
            case -5: var_s2 = 0; break;
            }
            /* Repeated stores preserve GCC loop-invariant scheduling. */
            D_8013AF8E = 2;
            D_8013AF8E = 2;
            D_8013AF8E = 2;
        }
        func_800286EC(0);
        func_8002E540(0);
        func_80141B30();
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    D_800EC410.unk8128 = var_s2;
    func_80141AE4();
    func_80010000(9, 0);
    return 0;
}
