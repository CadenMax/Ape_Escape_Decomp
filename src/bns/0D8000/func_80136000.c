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
    u8 pad812A[0x40];
    s16 unk816A;
    u8 pad816C[0x156];
    u16 unk82C2;
} Main;

extern u8 D_80136CF8[];
extern s16 D_80136CF0;
extern void func_801362B8(void);
extern s16 D_801391BA;
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80136CC4(void);
extern s32 func_80137470(void);
extern s16 D_80136CF4;
typedef struct { u8 pad[0x158]; s32 unk158; s32 unk15C; s32 unk160; } Input;
extern Input D_800E53E0;
extern void Sound_PlaySE_800878D0(s32);
extern void func_8013690C(void);
extern Main D_800EC410;
extern Unk8 D_80136CE0;
extern s16 D_8013AF7E;
extern s16 D_80136CF2;
extern s16 D_8013AF90;

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 func_80136A28(void);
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

s32 func_80136000(void) {
    Unk8 sp10;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    Elem *p;

    sp10 = D_80136CE0;
    Load_StartList_80011194(D_80136CF8);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    func_800286EC(0);
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);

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
    D_80136CF2 = 0;
    D_80136CF4 = 0x1E;

    while (1) {
        func_80013254(2);
        func_8005DF78();
        if (func_80136A28() < 0) {
            if (D_80136CF0 == 1) {
                break;
            }
            D_80136CF0 = 1;
            D_80136CF2 = 0;
            D_80136CF4 = 0x1E;
        }
        if (D_80136CF2 == 1 && (D_800E53E0.unk160 & D_800E53E0.unk158 & 0x860)) {
            Sound_PlaySE_800878D0(2);
            D_80136CF2 = 2;
            D_80136CF4 = 0;
        }
        func_801362B8();
        func_800286EC(0);
        func_8002E540(2);
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    D_800EC410.unk8128 = 0xD;
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    return 0;
}
