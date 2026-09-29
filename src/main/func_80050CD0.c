#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 unk00[0xE0];
    u32 unkE0;
} Unk800E6A20;

extern Unk800E6A20 D_800E6A20_zako[];
extern s16 D_800E78A0;

Unk800E6A20 *func_80050CD0(void) {
    s32 i;

    for (i = 0; i < D_800E78A0; i++) {
        if (((D_800E6A20_zako[i].unkE0 >> 4) & 1) == 0) {
            return &D_800E6A20_zako[i];
        }
    }
    return (Unk800E6A20 *)0;
}
