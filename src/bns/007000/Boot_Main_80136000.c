#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} GRECT;

typedef struct {
    u8 draw[0x5C];
    u8 disp[0x4078 - 0x5C];
} Elem;

typedef struct {
    s32 unk00;
    u8 *prim;
    u32 *ot;
    s32 index;
    Elem elems[2];
    u8 pad[0x8128 - 0x10 - 0x80F0];
    s16 unk8128;
    u8 pad812A[0x8162 - 0x812A];
    s16 unk8162;
    s16 unk8164;
    u8 pad8166[0x816C - 0x8166];
    s16 unk816C;
} Main;

typedef struct {
    u8 b0;
    u8 b1;
} Pad;

extern Main D_800EC410;
extern GRECT D_80136B40;
extern u8 D_80136B50[];
extern Pad D_800E5390;

extern s32 func_8002E540(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80028654(s32);
extern void func_80028370(s32);
extern void func_800284E4(s32);
extern void func_80028870(GRECT *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_80136920(void);
extern s32 func_80136428(void);
extern void func_80086248(void);
extern s32 func_801362A8(void);
extern s32 func_80136538(void);
extern s32 func_801366FC(void);
extern void func_800870A8(s32);
extern void func_80028900(GRECT *, s32, s32, s32);
extern void func_8005D00C(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void Load_StartTable_80011104(s32, s32);

/* Boot sequence, game mode 0 (module bns.007000). Waits 240 VSyncs, then runs
 * func_801362A8 and func_80136538 (each starts stream 0 / 6 with
 * Load_StartTable_80011104 and waits on it; probably the logo movies, unverified), then
 * func_801366FC only when the pad's type nibble is not 7 (7 = analog), then
 * sets mode 0x1A (opening cutscene). */
s32 Boot_Main_80136000(void) {
    GRECT r;
    s32 t;

    r = D_80136B40;
    func_8002E540(0);
    t = func_8002E540(-1);
    Load_StartList_80011194(D_80136B50);
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    while (func_8002E540(-1) - t < 0xF0) {
        func_8002E540(0);
    }
    func_8002E540(0);
    func_80028654(0);
    func_80028370(0);
    func_800284E4(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x100;
    func_80028870(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x100;
    r.w = 0x280;
    r.h = 0x100;
    func_80028870(&r, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    D_800EC410.unk816C = 0;
    func_80136920();
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x200;
    func_80136428();
    func_80086248();
    if (func_801362A8() < 0) {
        return 0;
    }
    if (func_80136538() < 0) {
        return 0;
    }
    if (D_800E5390.b0 != 0 || (D_800E5390.b1 >> 4) != 7) {
        if (func_801366FC() < 0) {
            return 0;
        }
    }
    func_800870A8(1);
    func_80028900(&r, 0, 0, 0);
    func_800286EC(0);
    func_8005D00C();
    func_80028F1C(D_800EC410.elems[D_800EC410.index].disp);
    func_80028D50(D_800EC410.elems[D_800EC410.index].draw);
    Load_StartTable_80011104(0, 0xC);
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    D_800EC410.unk8128 = 0x1A;
    D_800EC410.unk8162 = 2;
    D_800EC410.unk8164 = 4;
    return 0;
}
