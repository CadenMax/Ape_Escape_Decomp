#include "ctx.h"

typedef struct E1934 {
    u8 pad0[0x1AA];
    u16 unk1AA;
} E1934;

extern E1934 *D_800E1934_spuRegs;

void Snd_SetInputEnable_800A29DC(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_800E1934_spuRegs->unk1AA |= 1;
        } else {
            D_800E1934_spuRegs->unk1AA |= 2;
        }
    } else {
        if (arg1 != 0) {
            D_800E1934_spuRegs->unk1AA &= ~1;
        } else {
            D_800E1934_spuRegs->unk1AA &= ~2;
        }
    }
}

void func_800A2A68(s16 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            D_800E1934_spuRegs->unk1AA |= 4;
        } else {
            D_800E1934_spuRegs->unk1AA |= 8;
        }
    } else {
        if (arg1 != 0) {
            D_800E1934_spuRegs->unk1AA &= ~4;
        } else {
            D_800E1934_spuRegs->unk1AA &= ~8;
        }
    }
}
