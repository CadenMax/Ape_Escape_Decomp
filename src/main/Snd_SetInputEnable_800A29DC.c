#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_800E1934_spuRegs;

void Snd_SetInputEnable_800A29DC(s16 on, s16 cd) {
    if (on != 0) {
        if (cd != 0) {
            D_800E1934_spuRegs->ctrl |= 1;
        } else {
            D_800E1934_spuRegs->ctrl |= 2;
        }
    } else {
        if (cd != 0) {
            D_800E1934_spuRegs->ctrl &= ~1;
        } else {
            D_800E1934_spuRegs->ctrl &= ~2;
        }
    }
}

void func_800A2A68(s16 on, s16 cd) {
    if (on != 0) {
        if (cd != 0) {
            D_800E1934_spuRegs->ctrl |= 4;
        } else {
            D_800E1934_spuRegs->ctrl |= 8;
        }
    } else {
        if (cd != 0) {
            D_800E1934_spuRegs->ctrl &= ~4;
        } else {
            D_800E1934_spuRegs->ctrl &= ~8;
        }
    }
}
