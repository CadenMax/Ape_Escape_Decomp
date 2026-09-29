#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} MyRect;

typedef struct {
    /* 0x0000 */ u8 unk0[0x5C];
    /* 0x005C */ u8 unk5C[0x14];
    /* 0x0070 */ u32 ot[0x1002];
} DrawBuffer; /* size 0x4078 */

typedef struct {
    /* 0x0000 */ u8 unk0[0xC];
    /* 0x000C */ s32 idx;
    /* 0x0010 */ DrawBuffer db[2];
} GfxWork;

typedef struct {
    /* 0x0000 */ u8 unk0[0x20];
    /* 0x0020 */ s32 unk20;
} SysWork;

extern SysWork D_800E3950;
extern GfxWork D_800EC410;

extern void func_80028900(MyRect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void Load_StartTable_80011104(s32, s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

s32 func_80136538(void) {
    MyRect rect;
    s32 counter;
    s32 flag;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    func_80028900(&rect, 0, 0, 0);
    func_800286EC(0);
    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    func_80028900(&rect, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    Load_StartTable_80011104(0, 6);

    counter = -1;
    flag = 1;
    while (1) {
        func_80013254(0);
        func_8005DF78();
        if (flag != 0) {
            if (Load_Poll_800116C0() < 0) {
                flag = 0;
            }
        }
        if (D_800E3950.unk20 != 6) {
            if (counter < 0) {
                counter = 0;
            }
        }
        if (counter >= 0) {
            counter++;
            if (counter >= 0xD3) {
                return 0;
            }
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(D_800EC410.db[D_800EC410.idx].unk5C);
        func_80028D50(&D_800EC410.db[D_800EC410.idx]);
        func_80028CE0(&D_800EC410.db[D_800EC410.idx].ot[0xFFF]);
    }
}
