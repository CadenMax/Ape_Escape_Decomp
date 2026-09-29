#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x84];
} Unk800E6A20;

extern s8 D_800E7870[];
extern Unk800E6A20 D_800E6A20_zako[];

u16 func_80052C6C(s16 arg0) {
    s32 idx;

    idx = D_800E7870[arg0];
    if (idx == -1) {
        return 0;
    }
    return D_800E6A20_zako[idx].unk5E;
}
