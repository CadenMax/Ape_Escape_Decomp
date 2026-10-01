#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x14];
    void *unk14;
    s32 (*unk18)(struct Pad *);
    u8 pad1C[0x30 - 0x1C];
    u8 *unk30;
    u8 pad34[0x36 - 0x34];
    u8 unk36;
    u8 unk37;
    u8 pad38[0x3C - 0x38];
    u8 *unk3C;
    u8 pad40[0x44 - 0x40];
    u8 unk44;
    u8 pad45;
    u8 unk46;
    u8 unk47;
    u8 pad48;
    u8 unk49;
    u8 unk4A;
    u8 pad4B[0x50 - 0x4B];
    u8 unk50;
    u8 pad51[0xE8 - 0x51];
    u8 unkE8;
} Pad;

extern void (*D_80118C04_padFuncClrInfo)(Pad *);
extern s32 LibPad_dirChkEngCmd_8011482C(Pad *);
extern s32 LibPad_padRecvAtLoadInfo_80112EE4(Pad *);

// Psy-Q LIBPAD padseqd.obj internal, same code as main's LIBPAD_PADSEQD_144 (0.78 op match): direct-mode sequence step.
void LibPad_dirRecvAuto_801144EC(Pad *p) {
    s32 old;
    s32 i;
    u32 r;

    old = p->unkE8;
    if ((p->unkE8 = p->unk3C[0] >> 4) == 0xF) {
        p->unkE8 = old;
    } else {
        p->unk30[0] = 0;
        p->unk30[1] = p->unk3C[0];
        for (i = 2; i < p->unk44; i++) {
            p->unk30[i] = p->unk3C[i];
        }
    }
    if ((p->unk3C[1] == 0 && (p->unk46 != 1 || p->unk14 != 0) && p->unk50 == 0) ||
        (LibPad_dirChkEngCmd_8011482C(p) == 0 && p->unk37 == 0 && p->unk4A == 0 && p->unkE8 != old)) {
        D_80118C04_padFuncClrInfo(p);
    }
    p->unk4A = 0;
    if ((u8)(p->unk46 - 2) < 0xFC && p->unk3C[0] != 0xF3) {
        D_80118C04_padFuncClrInfo(p);
    }
    if (p->unk46 == 0 || p->unk46 == 0xFF || p->unk36 != 0) {
        switch (p->unk46) {
        case 0:
            if (p->unkE8 == 0) {
                break;
            }
            p->unk49 = 1;
            p->unk46++;
            break;
        case 1:
            p->unk47 = 0;
            p->unk46++;
            break;
        case 0xFE:
            { s32 v = 0xFF; p->unk46 = v; }

            break;
        case 0xFF:
            break;
        default:
            if (p->unk18 != 0) { p->unk46 += p->unk18(p); } else { p->unk46 += LibPad_padRecvAtLoadInfo_80112EE4(p); }

            break;
        }
    }
}
