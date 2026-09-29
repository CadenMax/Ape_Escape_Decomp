#include "ctx.h"

typedef struct Struct6A20 {
    u8 pad0[0x7E];
    u8 unk7E;
    u8 pad7F[0xCA - 0x7F];
    s8 unkCA;
    u8 padCB;
    u8 unkCC;
    u8 padCD[0xE0 - 0xCD];
    u32 unkE0;
} Struct6A20;

extern s16 D_800E78A0;
extern Struct6A20 D_800E6A20_zako[];

void func_80054A28(s32 *arg0) {
    s32 i;

    i = D_800E78A0 - 1;
    if (i >= 0) {
        do {
            if (((D_800E6A20_zako[i].unkE0 >> 4) & 1) &&
                ((u32)(D_800E6A20_zako[i].unk7E - 0x68) < 2U)) {
                *arg0 &= ~(1 << D_800E6A20_zako[D_800E6A20_zako[i].unkCA].unkCC);
            }
            i--;
        } while (i >= 0);
    }
}
