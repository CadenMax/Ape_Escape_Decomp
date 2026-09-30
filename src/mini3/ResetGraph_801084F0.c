#include "ctx.h"

typedef struct {
    volatile u8 version;
    u8 que;
    u8 debug;
    u8 reverse;
    s16 w;
    s16 h;
    u8 pad8[4];
    void *drawSyncCb;
    u8 draw[0x5C];
    u8 disp[0x14];
} GEnv;

typedef struct {
    u8 pad0[0x34];
    s32 (*unk34)(s32);
} GpuFuncs;

extern GEnv D_80116448;
extern void (*D_80116444)();
extern GpuFuncs *D_80116440;
extern u8 D_80116400[];
extern s32 D_801164C8[];
extern s32 D_801164D4[];
extern char D_801002CC[];
extern char D_801002EC[];
extern char D_80100300[];
extern char D_8010032C[];
extern void func_8010B550(char *, ...);
extern void func_8010B4D4(void *, s32, s32);
extern void func_801111C0(void);
extern void func_8010B500(u32);
extern s32 func_8010ABF0(s32);
extern void func_80111220(s32, s32);

s32 ResetGraph_801084F0(s32 mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        func_8010B550(D_801002CC, D_80116400, &D_80116448);
    case 5:
        func_8010B4D4(&D_80116448, 0, 0x80);
        func_801111C0();
        func_8010B500((u32)D_80116440 & 0xFFFFFF);
        D_80116448.version = func_8010ABF0(mode);
        D_80116448.que = 1;
        D_80116448.w = D_801164C8[D_80116448.version];
        D_80116448.h = D_801164D4[D_80116448.version];
        func_8010B4D4(D_80116448.draw, -1, 0x5C);
        func_8010B4D4(D_80116448.disp, -1, 0x14);
        return D_80116448.version;
    }
    if (D_80116448.debug >= 2) {
        D_80116444(D_801002EC, mode);
    }
    return D_80116440->unk34(1);
}
