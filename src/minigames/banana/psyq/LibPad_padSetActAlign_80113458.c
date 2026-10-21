#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 size;                            // actuator entry byte 2 = InfoActSize
    u8 unk3;
    u8 unk4;
} Slot;

typedef struct Pad {
    u8 pad0[4];
    Slot *actInfo;                      // actuator info, 5 bytes each (PadInfoAct)
    u8 pad8[0x14 - 0x8];
    void *sendFunc;                     // command-sequence send step
    void *recvFunc;                     // command-sequence receive step
    u8 pad1C[0x20 - 0x1C];
    u8 *alignData;                      // PadSetActAlign data argument
    u8 pad24[0x2C - 0x24];
    u8 *cmdData;                        // command data
    u8 pad30[0x35 - 0x30];
    u8 cmdLen;                          // command data length
    u8 cmd;                             // pending command byte, 0 = plain read
    u8 pad37[0x46 - 0x37];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 pad47[0x5D - 0x47];
    u8 actAlign[6];                     // actuator alignment table, 6 bytes, 0xFF = unused
    u8 pad63[0xE9 - 0x63];
    u8 actCount;                        // actuators (PadInfoAct with act < 0)
} Pad;

extern s32 (*D_80118C1C_padFuncChkEng)(Pad *);

static void LibPad_sendAtActAlign_801134C0(Pad *p);
static s32 LibPad_recvAtActAlign_801134DC(Pad *p);

// Psy-Q LIBPAD _padSetActAlign, op-for-op twin of mini1/mini2.
s32 LibPad_padSetActAlign_80113458(Pad *p, u8 *data) {
    if (D_80118C1C_padFuncChkEng(p) != 0) {
        return 0;
    }

    p->step = 1;
    p->sendFunc = LibPad_sendAtActAlign_801134C0;
    p->alignData = data;
    p->recvFunc = LibPad_recvAtActAlign_801134DC;
    return 1;
}

static void LibPad_sendAtActAlign_801134C0(Pad *p) {
    p->cmd = 0x4D;
    p->cmdLen = 6;
    p->cmdData = p->alignData;
}

static s32 LibPad_recvAtActAlign_801134DC(Pad *p) {
    s32 i, j, n, lim;
    u8 *s;

    i = 0;

    if (p->actCount != 0) {
    do {
        s = p->alignData;
        n = 0;

        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                n++;
            }
        }

        lim = p->actInfo[i].size;
        s = p->alignData;

        if (lim == 0) {
            lim = 1;
        }

        for (j = 0; j < 6; j++) {
            if (*s++ == i) {
                if (n < lim) {
                    p->actAlign[j] = 0xFF;
                    n--;
                } else {
                    p->actAlign[j] = i;
                }
            }
        }
    } while (++i < p->actCount);
    }

    p->step = 0xFE;
    return 0;
}
