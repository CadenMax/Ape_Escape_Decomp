#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern s32 D_800A8B38_demoPlaying;

extern s32 func_8002B90C(s32, u8 *, s32);
extern s32 func_8002B618(s32, s32, s32);
extern s32 func_8002B8C4(s32, s32, s32);
extern s32 func_8002B710(s32, s32, s32);
extern s32 func_8002B88C(s32, u8 *);
extern s32 Pad_WaitStable_80012FA4(void);

s32 Pad_Setup_80012CA0(s32 mode) {
    s32 i, n, t;
    s32 *q;
    Pad *p;

    if (mode == 0) {
        func_8002B90C(0, D_800E53E0_pad.motor, 2);
        func_8002B90C(0x10, D_800E53E0_pad.act2, 0);
        D_800E53E0_pad.id2 = 0;
        D_800E53E0_pad.id = 0;
        D_800E53E0_pad.actAligned = 0;
        if (D_800A8B38_demoPlaying == 0) {
            D_800E53E0_pad.head = 0;
            D_800E53E0_pad.held2 = 0;
            D_800E53E0_pad.held = 0;
            for (i = 0; i < 40; i++) {
                D_800E53E0_pad.samples[i].w = 0;
                D_800E53E0_pad.rightGesture[i] = 0;
            }
            for (i = 0; i < 6; i++) {
                D_800E53E0_pad.actAlign[i] = 0xFF;
            }
        }
        q = (s32 *)D_800E53E0_pad.motor;
        q[0] = 0;
        q[1] = 0;
        q[11] = 0;
        return 0;
    }
    if (Pad_WaitStable_80012FA4() == -1) {
        return -1;
    }
    p = &D_800E53E0_pad;
    if (!(p->flags & 1)) {
        if (func_8002B618(0, 1, 0) != 7) {
            n = func_8002B618(0, 4, -1);
            for (i = 0; i < n; i++) {
                if (func_8002B618(0, 4, i) == 7) {
                    for (;;) {
                        if (func_8002B8C4(0, i, 3)) {
                            break;
                        }
                        if (Pad_WaitStable_80012FA4() == -1) {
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
                D_800E53E0_pad.flags = 1;
                goto next;
            }
        } while (Pad_WaitStable_80012FA4() != -1);
        return -1;
    }
next:
    if (Pad_WaitStable_80012FA4() == -1) {
        return -1;
    }
    if (D_800E53E0_pad.actAligned == 0) {
        n = func_8002B710(0, -1, 0);
        for (i = 0; i < n; i++) {
            t = func_8002B710(0, i, 1);
            if (t == 1) {
                switch (func_8002B710(0, i, 2)) {
                case 2:
                    D_800E53E0_pad.actAlign[0] = i;
                    break;
                case 1:
                    D_800E53E0_pad.actAlign[1] = i;
                    break;
                }
            }
        }
        for (;;) {
            if (func_8002B88C(0, D_800E53E0_pad.actAlign)) {
                break;
            }
            if (Pad_WaitStable_80012FA4() == -1) {
                return -1;
            }
        }
        D_800E53E0_pad.flags |= 2;
        D_800E53E0_pad.actAligned = 1;
    }
    Pad_WaitStable_80012FA4();
    return 0;
}
