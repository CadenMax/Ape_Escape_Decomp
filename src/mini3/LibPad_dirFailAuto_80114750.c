#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x30];
    u8 *unk30;
    u8 pad34[0x3C - 0x34];
    u8 *unk3C;
    u8 pad40[0x46 - 0x40];
    u8 unk46;
    u8 pad47[2];
    u8 unk49;
    u8 unk4A;
    u8 pad4B;
    s32 unk4C;
    u8 pad50[0xE8 - 0x50];
    u8 unkE8;
} Pad;

extern void (*D_80118C04_padFuncClrInfo)(Pad *);

// Psy-Q LIBPAD _dirFailAuto (0.99 op match to main 0x8002DD38).
void LibPad_dirFailAuto_80114750(Pad *p) {
    p->unk4C++;
    if (p->unk46 != 0) {
        if (p->unk46 == 1) {
            if (p->unk4A < 2) {
                p->unk4A++;
                return;
            }
            p->unk49 = 2;
            p->unk46 = 0xFF;
            return;
        }
        if (p->unk4A < 4) {
            p->unk4A++;
            return;
        }
        if (p->unk49 != 0) {
            D_80118C04_padFuncClrInfo(p);
        }
    }
    if (*p->unk3C != 0xF3) {
        *p->unk30 = 0xFF;
        p->unk30[1] = 0;
        p->unkE8 = 0;
    }
}
