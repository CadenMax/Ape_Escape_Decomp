#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u8 unk0[0x5C];
    s32 unk5C;
    u8 unk60[0x4074 - 0x60];
    s32 unk4074;
} Elem;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Elem arr[2];
} Foo;

typedef struct {
    u8 unk0[0x20];
    s32 unk20;
} Bar;

extern Foo D_800EC410;
extern Bar D_800E3950;

extern void func_80028900(Rect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void Load_StartTable_80011104(s32, s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

s32 func_801362A8(void) {
    Rect sp10;
    s32 var_s1;
    s32 var_s2;

    sp10.x = 0;
    sp10.y = 0;
    sp10.w = 0x280;
    sp10.h = 0x100;
    func_80028900(&sp10, 0, 0, 0);
    func_800286EC(0);
    sp10.x = 0;
    sp10.y = 0x100;
    sp10.w = 0x280;
    sp10.h = 0x100;
    func_80028900(&sp10, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    Load_StartTable_80011104(0, 0);

    D_800EC410.unkC = 1;
    D_800EC410.unk4 = D_800EC410.arr[D_800EC410.unkC].unk4074;
    func_80028F1C(&D_800EC410.arr[1].unk5C);
    var_s1 = -1;
    var_s2 = 1;
    func_80028D50(&D_800EC410.arr[D_800EC410.unkC]);

    while (1) {
        func_80013254(0);
        func_8005DF78();
        if (var_s2 != 0) {
            if (Load_Poll_800116C0() < 0) {
                var_s2 = 0;
            }
        }
        if (D_800E3950.unk20 != 0) {
            if (var_s1 < 0) {
                var_s1 = 0;
            }
        }
        if (var_s1 >= 0) {
            var_s1++;
            if (var_s1 >= 0xD3) {
                if (var_s2 == 0) {
                    break;
                }
            }
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
    }
    return 0;
}
