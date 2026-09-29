#include "ctx.h"

typedef struct {
    u8 pad0[0x28];
    u16 unk28;
    u8 pad2A[0x54];
    u8 unk7E;
    u8 pad7F[0x1D];
    u16 unk9C;
    u8 pad9E[0x42];
    u32 unkE0;
} Actor;

extern s16 D_800E78A0;
extern Actor D_800E6A20_zako[];

void func_8013E600(void) {
    s32 i;

    for (i = D_800E78A0 - 1; i >= 0; i--) {
        if (D_800E6A20_zako[i].unk7E == 0x1A && ((D_800E6A20_zako[i].unkE0 >> 4) & 1)) {
            D_800E6A20_zako[i].unk9C = D_800E6A20_zako[i].unk28;
        }
    }
}
