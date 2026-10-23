// pad.c: the controller, first part: libpad setup (main mode, actuator alignment), the state wait, the
// stick reads and the demo input, 0x80012CA0-0x80013254, Pad_Setup .. Demo_NextInput in address order.
// The link layout shows one original file from Pad_Setup to Pad_StopVibrate (0x80012CA0-0x80014258; nop
// padding on both sides: 2 words after Sony's SetPriority, 2 before SetRCnt at 0x80014260, no boundary in
// between); it is split in two only because no single compiler setting of this build reproduces both
// halves: Pad_Setup needs the default register count and Pad_Update needs -mhard-float (the
// loop-invariant hoisting pin). The rest is pad_tail.c. Both halves use GNU as.
#include "ctx.h"
#include "pad.h"

// A demo input record (D_800A8B30_demoInput).
typedef struct {
    s32 stick;                          // stick sample word written to Pad.samples[head]
    u32 buttons;                        // raw active-low button bytes; 0 ends the demo
} DemoInputRec;

extern Pad D_800E53E0_pad;
extern s32 D_800A8B38_demoPlaying;
extern PadRecv D_800E5390_padBufs[2];
extern DemoInputRec *D_800A8B30_demoInput;
extern s32 D_800A8B34_demoInputIdx;

s32 Pad_WaitStable_80012FA4(void);
extern s32 PadSetAct(s32, u8 *, s32);
extern s32 PadInfoMode(s32, s32, s32);
extern s32 PadSetMainMode(s32, s32, s32);
extern s32 PadInfoAct(s32, s32, s32);
extern s32 PadSetActAlign(s32, u8 *);
extern s32 PadGetState(s32);

// ---- Setup and reading ---------------------------------------------------

s32 Pad_Setup_80012CA0(s32 mode) {
    s32 i, n, t;
    s32 *q;
    Pad *p;

    if (mode == 0) {
        PadSetAct(0, D_800E53E0_pad.motor, 2);
        PadSetAct(0x10, D_800E53E0_pad.act2, 0);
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
        if (PadInfoMode(0, 1, 0) != 7) {
            n = PadInfoMode(0, 4, -1);
            for (i = 0; i < n; i++) {
                if (PadInfoMode(0, 4, i) == 7) {
                    while (!PadSetMainMode(0, i, 3)) {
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
        while (!PadSetMainMode(0, PadInfoMode(0, 3, 0), 3)) {
            if (Pad_WaitStable_80012FA4() == -1) {
                return -1;
            }
        }

        D_800E53E0_pad.flags = 1;
    }
next:
    if (Pad_WaitStable_80012FA4() == -1) {
        return -1;
    }

    if (D_800E53E0_pad.actAligned == 0) {
        n = PadInfoAct(0, -1, 0);
        for (i = 0; i < n; i++) {
            t = PadInfoAct(0, i, 1);
            if (t == 1) {
                switch (PadInfoAct(0, i, 2)) {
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
            if (PadSetActAlign(0, D_800E53E0_pad.actAlign)) {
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

s32 Pad_WaitStable_80012FA4(void) {
    s32 v;

    v = PadGetState(0);
    while (v != 6) {
        if (v == 0) {
            return -1;
        }

        if (v == 2) {
            return -1;
        }

        v = PadGetState(0);
    }

    return 0;
}

void Pad_ReadSticks_8001300C(void) {
    u32 idx;
    u8 *p;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = D_800E53E0_pad.samples[idx].ub;

    if (D_800A8B38_demoPlaying == 0) {
        if (D_800E5390_padBufs[0].id != 0x73) {
            D_800E5390_padBufs[0].rx = 0x80;
            D_800E5390_padBufs[0].ry = 0x80;
            D_800E5390_padBufs[0].lx = 0x80;
            D_800E5390_padBufs[0].ly = 0x80;
        }

        p[0] = D_800E5390_padBufs[0].rx + 0x80;
        p[1] = 0x7F - D_800E5390_padBufs[0].ry;
        p[2] = D_800E5390_padBufs[0].lx + 0x80;
        p[3] = 0x7F - D_800E5390_padBufs[0].ly;
        D_800E53E0_pad.rightGesture[idx] = 0;
        D_800E53E0_pad.head = idx;
    }
}

void Pad_FixRecv_800130D8(u8 *buf) {
    s32 status;

    status = buf[0];
    if (status == 0xFF) {
        buf[2] = status;
        buf[3] = status;
    }

    if ((buf[1] & 0xF) < 3U) {
        buf[4] = 0x80;
        buf[5] = 0x80;
        buf[6] = 0x80;
        buf[7] = 0x80;
    }
}

// ---- Demo input ----------------------------------------------------------

// Attract-demo playback, called each frame by Pad_Update_80013254 while
// D_800A8B38_demoPlaying is set (the title's idle timeout starts a demo, mode
// 0x24). Feeds the next recorded pad word from D_800A8B30_demoInput (at most 0xE0F
// frames) into the controller buffer D_800E53E0_pad. Returns an exit reason for
// Game_Transition_8005D130: 0x22 when a real button is pressed, 0x20 when the recording
// ends, else 0.
s32 Demo_NextInput_80013120(void) {
    u32 idx;
    s32 *p;
    u32 b;
    s32 nb;
    s32 n;
    PadRecv *pad;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = &D_800E53E0_pad.samples[idx].w;
    n = D_800A8B34_demoInputIdx;
    pad = &D_800E5390_padBufs[0];
    if (pad->status != 0xFF && (~((pad->btn[0] << 8) | pad->btn[1]) & 0x9F0)) {
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x22;
    }

    if (D_800A8B30_demoInput[n].buttons == 0) {
end:
        D_800A8B38_demoPlaying = 0;
        D_800A8B34_demoInputIdx = 0;
        return 0x20;
    }

    *p = D_800A8B30_demoInput[n].stick;
    *(u16 *)&pad->btn[0] = D_800A8B30_demoInput[n].buttons;
    b = D_800A8B30_demoInput[n].buttons;
    nb = ~(((b & 0xFF) << 8) | (b >> 8));
    D_800E53E0_pad.changed = D_800E53E0_pad.held ^ nb;
    D_800E53E0_pad.held = nb;
    D_800E53E0_pad.rightGesture[idx] = 0;
    D_800E53E0_pad.head = idx;

    if (n >= 0xE0F) {
        // shares the end-of-demo block above; a copy here does not merge. Needed for the byte match
        goto end;
    }

    D_800A8B34_demoInputIdx = n + 1;
    return 0;
}
