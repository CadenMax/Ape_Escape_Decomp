#include "ctx.h"

typedef struct {
    s32 unk0[40];
    u8 padA0[4];
    s16 unkA4[40];
    u8 padF4[0x144 - 0xF4];
    s16 unk144;
    s16 unk146;
    s32 unk148;
    s32 unk14C;
    u8 align[6];
    u8 unk156;
    u8 pad157;
    s32 unk158;
    s32 unk15C;
    u8 pad160[0x170 - 0x160];
    s32 unk170;
    s32 flags;
} PadState;

extern PadState D_800E53E0;
extern s32 D_800A8B38_demoPlaying;

extern s32 func_8002B90C(s32, u8 *, s32);
extern s32 func_8002B618(s32, s32, s32);
extern s32 func_8002B8C4(s32, s32, s32);
extern s32 func_8002B710(s32, s32, s32);
extern s32 func_8002B88C(s32, u8 *);
extern s32 func_80012FA4(void);

s32 func_80012CA0(s32 mode) {
    s32 i, n, t;
    s32 *q;
    PadState *p;

    if (mode == 0) {
        func_8002B90C(0, (u8 *)&D_800E53E0.unk148, 2);
        func_8002B90C(0x10, (u8 *)&D_800E53E0.unk14C, 0);
        D_800E53E0.unk146 = 0;
        D_800E53E0.unk144 = 0;
        D_800E53E0.unk156 = 0;
        if (D_800A8B38_demoPlaying == 0) {
            D_800E53E0.unk170 = 0;
            D_800E53E0.unk15C = 0;
            D_800E53E0.unk158 = 0;
            for (i = 0; i < 40; i++) {
                D_800E53E0.unk0[i] = 0;
                D_800E53E0.unkA4[i] = 0;
            }
            for (i = 0; i < 6; i++) {
                D_800E53E0.align[i] = 0xFF;
            }
        }
        q = &D_800E53E0.unk148;
        q[0] = 0;
        q[1] = 0;
        q[11] = 0;
        return 0;
    }
    if (func_80012FA4() == -1) {
        return -1;
    }
    p = &D_800E53E0;
    if (!(p->flags & 1)) {
        if (func_8002B618(0, 1, 0) != 7) {
            n = func_8002B618(0, 4, -1);
            for (i = 0; i < n; i++) {
                if (func_8002B618(0, 4, i) == 7) {
                    for (;;) {
                        if (func_8002B8C4(0, i, 3)) {
                            break;
                        }
                        if (func_80012FA4() == -1) {
                            return -1;
                        }
                    }
                    p->flags = 1;
                    goto next;
                }
            }
            return -1;
        }
        do {
            if (func_8002B8C4(0, func_8002B618(0, 3, 0), 3)) {
                D_800E53E0.flags = 1;
                goto next;
            }
        } while (func_80012FA4() != -1);
        return -1;
    }
next:
    if (func_80012FA4() == -1) {
        return -1;
    }
    if (D_800E53E0.unk156 == 0) {
        n = func_8002B710(0, -1, 0);
        for (i = 0; i < n; i++) {
            t = func_8002B710(0, i, 1);
            if (t == 1) {
                switch (func_8002B710(0, i, 2)) {
                case 2:
                    D_800E53E0.align[0] = i;
                    break;
                case 1:
                    D_800E53E0.align[1] = i;
                    break;
                }
            }
        }
        for (;;) {
            if (func_8002B88C(0, D_800E53E0.align)) {
                break;
            }
            if (func_80012FA4() == -1) {
                return -1;
            }
        }
        D_800E53E0.flags |= 2;
        D_800E53E0.unk156 = 1;
    }
    func_80012FA4();
    return 0;
}
