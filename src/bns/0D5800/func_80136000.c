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
    u16 unk8128;
    u8 pad812A[0x38];
    s16 unk8162;
    u8 pad8164[0x82C2 - 0x8164];
    u16 unk82C2;
} Main;

extern Main D_800EC410;
extern Unk8 D_80137830;
extern u8 D_80137840[];
extern u8 D_80137860[];

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void func_80086248(void);
extern void func_80136590(void);
extern void func_80136E58(void);
extern void func_80137374(void);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern void func_8008C470(void);
extern s32 func_80136730(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_800870A8(s32);

s32 func_80136000(void) {
    Unk8 sp10;
    s32 idx;
    s32 i;
    Elem *p;

    sp10 = D_80137830;
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    if (D_800EC410.unk8128 == 0x1D) {
        Load_StartList_80011194(D_80137840);
    } else {
        Load_StartList_80011194(D_80137860);
    }
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    func_80086248();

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
    D_800EC410.unk82C2 |= 2;
    func_80136590();
    func_80136E58();
    func_80137374();

    while (1) {
        func_80013254(0);
        func_8005DF78();
        func_8008C470();
        if (func_80136730() != 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    func_800870A8(1);
    if (D_800EC410.unk8128 == 0x1D) {
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 5;
    } else {
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 6;
    }
    return 0;
}
