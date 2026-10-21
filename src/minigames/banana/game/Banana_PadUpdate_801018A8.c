#include "ctx.h"

typedef struct {
    u8 unk0[8];
    u8 status;                          // receive buffer status, 0 = data valid (PadRecv.status)
    u8 unk9;
    u8 btn0;                            // first button byte, active low (PadRecv.btn[0])
    u8 btn1;                            // second button byte, active low (PadRecv.btn[1])
    u8 rx;                              // right stick X (PadRecv.rx)
    u8 ry;                              // right stick Y (PadRecv.ry)
    u8 lx;                              // left stick X (PadRecv.lx)
    u8 ly;                              // left stick Y (PadRecv.ly)
    u8 pad10[0x22 - 0x10];
} PadBuf;

typedef struct {
    PadBuf buf[2];
    u8 pad44[0x4C - 0x44];
    u8 connected[2];                    // per port, set by Banana_PadSetConnected_8010180C
    u8 pad4E[2];
    u8 motor[2][2];                     // PadSetAct actuator bytes, 2 per port
    s32 motorTimer[2][2];               // frames left per motor; when it counts down below 0 it is held at 0 and the motor byte cleared
    u16 held[2];                        // buttons down per port, PAD_* bits (include/pad.h)
    u8 leftStick[2][2];                 // left stick X/Y per port (recv bytes 6/7)
    u8 rightStick[2][2];                // right stick X/Y per port (recv bytes 4/5)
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

        if (ps->connected[i] != 0 && ps->buf[i].status == 0) {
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

            ps->held[i] = ~((ps->buf[i].btn0 << 8) | ps->buf[i].btn1);
            ps->rightStick[i][0] = ps->buf[i].rx;
            ps->rightStick[i][1] = ps->buf[i].ry;
            ps->leftStick[i][0] = ps->buf[i].lx;
            ps->leftStick[i][1] = ps->buf[i].ly;
        }
    }
}

// returns port i's right stick bytes (rx, ry)
u8 *Banana_PadGetRightStick_801019C4(PadState *ps, s32 i) {
    return ps->rightStick[i];
}

// returns port i's left stick bytes (lx, ly)
u8 *Banana_PadGetLeftStick_801019D4(PadState *ps, s32 i) {
    return ps->leftStick[i];
}

// returns port i's held buttons
u16 Banana_PadGetHeld_801019E4(PadState *ps, s32 i) {
    return ((u16 *)ps)[i + 0x32];
}
