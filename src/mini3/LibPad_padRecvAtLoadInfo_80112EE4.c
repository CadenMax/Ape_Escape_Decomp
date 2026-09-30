#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x3C];
    u8 * volatile unk3C;
    u8 pad40[0x46 - 0x40];
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 pad4A[0x63 - 0x4A];
    u8 unk63[0xE3 - 0x63];
    u8 unkE3;
    u8 unkE4;
    u8 padE5;
    u16 unkE6;
    u8 padE8;
    u8 unkE9;
    u8 unkEA;
    u8 padEB;
    s32 unkEC;
} Pad;

extern s32 LibPad_padGetActSize_80113030(Pad *);
extern void func_80113068(Pad *, u8 *);

// Psy-Q LIBPAD _padRecvAtLoadInfo (main 0x8002CE30 slot, between _padSendAtLoadInfo and _padGetActSize): stores the actuator info the pad answered.
s32 LibPad_padRecvAtLoadInfo_80112EE4(Pad *p) {
    u8 *q;

    switch (p->unk46) {
    case 2:
        p->unkE3 = p->unk3C[3];
        p->unkE4 = p->unk3C[4];
        p->unkE6 = 0;
        p->unkE9 = p->unk3C[5];
        p->unkEA = p->unk3C[6];
        p->unkEC = 0;
        break;
    case 3:
        q = p->unk3C;
        p->unkE6 = (q[4] << 8) + q[5];
        p->unk47 = 0;
        break;
    case 4:
        p->unkEC += ((p->unk3C[4] + 3) & ~3) + 8;
        if (++p->unk47 < p->unkEA) {
            return 0;
        }
        if (LibPad_padGetActSize_80113030(p) > 0x80) {
            p->unk46 = 0xFE;
            p->unk49 = 2;
        } else {
            p->unk46 = 0xFF;
            func_80113068(p, p->unk63);
            p->unk46 = 2;
        }
        return 0;
    }
    return 1;
}
