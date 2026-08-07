#include "ctx.h"

typedef struct DrawBuf {
    /* 0x0000 */ u8 unk0[0x70];
    /* 0x0070 */ u32 ot[0x1000];
    /* 0x4070 */ u32 term;
    /* 0x4074 */ u32 unk4074;
} DrawBuf;

typedef struct DrawEnv {
    /* 0x0000 */ s32 unk0;
    /* 0x0004 */ u32 unk4;
    /* 0x0008 */ u32 *unk8;
    /* 0x000C */ s32 unkC;
    /* 0x0010 */ DrawBuf bufs[2];
} DrawEnv;

extern DrawEnv D_800EC410;
extern void func_80028BD8(u32 *ot, s32 n);

void func_8005DF78(void) {
    DrawBuf *buf;
    s32 idx;

    idx = D_800EC410.unkC ^ 1;
    D_800EC410.unkC = idx;
    buf = &D_800EC410.bufs[idx];
    D_800EC410.unk4 = buf->unk4074;
    D_800EC410.unk8 = buf->ot;
    buf->term = 0xFFFFFF;
    func_80028BD8(buf->ot, 0x1000);
    buf->ot[0] = (buf->ot[0] & 0xFF000000) | ((u32)&buf->term & 0xFFFFFF);
}
