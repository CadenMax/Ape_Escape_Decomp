#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 pad19[0x5C - 0x19];
} DrawEnv;

typedef struct {
    u8 pad[0x14];
} DispEnv;

typedef struct {
    DrawEnv draw;
    DispEnv disp;
    Tag ot[0x1000];
    u8 pad[8];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 pad[0x10];
    u32 flags;
} Unk4F4;

extern GfxCtx D_800EC410;
extern Unk4F4 *D_8013C4F4;

extern void func_801367F0(void);
extern void func_800286EC(s32);
extern void func_8005DF78(void);
extern void func_8009BAA8(s32, s32, s32);
extern void func_8002E540(s32);
extern void func_80028F1C(DispEnv *);
extern void func_80028D50(DrawEnv *);
extern void func_80028CE0(Tag *);

void func_80136F08(void) {
    s32 i = 0;

    if ((D_8013C4F4->flags >> 3) & 1) {
        D_800EC410.bufIdx ^= 1;
        func_801367F0();
        func_800286EC(i);
        D_800EC410.buf[1].draw.isbg = 0;
        D_800EC410.buf[0].draw.isbg = 0;
        do {
            func_8005DF78();
            func_8009BAA8(0x1E, 0x1E, i);
            func_800286EC(0);
            func_8002E540(0);
            func_80028F1C(&D_800EC410.buf[D_800EC410.bufIdx].disp);
            func_80028D50(&D_800EC410.buf[D_800EC410.bufIdx].draw);
            func_80028CE0(&D_800EC410.buf[D_800EC410.bufIdx].ot[0xFFF]);
            i += 4;
        } while (i < 0x100);
        D_800EC410.buf[1].draw.isbg = 1;
        D_800EC410.buf[0].draw.isbg = 1;
    }
}
