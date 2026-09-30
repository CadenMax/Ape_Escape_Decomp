#include "ctx.h"

typedef struct {
    u8 unk0[8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 pad10[0x22 - 0x10];
} PadBuf;

typedef struct {
    PadBuf buf[2];
    u8 pad44[0x4C - 0x44];
    u8 unk4C[2];
    u8 pad4E[2];
    u8 unk50[2][2];
    s32 unk54[2][2];
    u16 unk64[2];
    u8 unk68[2][2];
    u8 unk6C[2][2];
} PadState;

extern void Banana_PadCheckPort_801015A4(PadState *, s32);

void Banana_PadUpdate_801018A8(PadState *ps) {
    s32 i, j;
    s32 *t;
    u8 *f;

    for (i = 0; ; i++) {
        if (i >= 2) {
            return;
        }
        Banana_PadCheckPort_801015A4(ps, i);
        if (ps->unk4C[i] != 0 && ps->buf[i].unk8 == 0) {
            j = 0;
            f = (u8 *)((s32)ps + i * 2 + 0x50);
            t = (s32 *)((s32)ps + i * 8 + 0x54);
            for (; j < 2; j++) {
                if (--*t < 0) {
                    *t = 0;
                    f[j] = 0;
                }
                t++;
            }
            ps->unk64[i] = ~((ps->buf[i].unkA << 8) | ps->buf[i].unkB);
            ps->unk6C[i][0] = ps->buf[i].unkC;
            ps->unk6C[i][1] = ps->buf[i].unkD;
            ps->unk68[i][0] = ps->buf[i].unkE;
            ps->unk68[i][1] = ps->buf[i].unkF;
        }
    }
}

u8 *func_801019C4(PadState *ps, s32 i) {
    return ps->unk6C[i];
}

u8 *func_801019D4(PadState *ps, s32 i) {
    return ps->unk68[i];
}

u16 func_801019E4(PadState *ps, s32 i) {
    return ((u16 *)ps)[i + 0x32];
}
