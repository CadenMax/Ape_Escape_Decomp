#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct {
    /* 0x0000 */ u8 draw[0x5C];
    /* 0x005C */ u8 disp[0x14];
    /* 0x0070 */ u32 ot[0x1002];
} GfxBuf; /* 0x4078 */

typedef struct {
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ s32 idx;
    /* 0x10 */ GfxBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;

extern void func_80028900(Rect16 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void Cd_ReadFile_800112E4(s32, void *);
extern void func_8001256C(s32);
extern void Tim_LoadList_80068D70(void *);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern void Cd_Manage_800125B8(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

// Shows image file 0x22 for 0xF0 frames. Boot_Main only calls it when the
// controller is not analog, so it is probably the DualShock notice.
s32 func_801366FC(void) {
    Rect16 rect;
    s32 i;
    GfxCtx *ctx;
    u32 dispBase;
    u32 drawBase;
    u32 otBase;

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
    Cd_ReadFile_800112E4(0x22, (void *)0x80154000);
    func_8001256C(0);
    Tim_LoadList_80068D70((void *)0x80154000);
    func_800286EC(0);
    func_8002E540(2);

    i = 0;
    ctx = &D_800EC410;
    dispBase = (u32)ctx->buf[0].disp;
    drawBase = (u32)ctx->buf[0].draw;
    otBase = (u32)ctx->buf[0].ot;
    while (1) {
        func_80013254(0);
        func_8005DF78();
        if (i >= 0) {
            i++;
            if (i >= 0xF1) {
                return 0;
            }
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C((void *)(ctx->idx * 0x4078 + dispBase));
        func_80028D50((void *)(ctx->idx * 0x4078 + drawBase));
        func_80028CE0((void *)(ctx->idx * 0x4078 + otBase + 0x3FFC));
    }
}
