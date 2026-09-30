#include "ctx.h"
#include "zako.h"

extern s16 D_800E78A0;
extern Zako D_800E6A20_zako[];

// clears from a room-kill mask the spawn bits of parents (unkCA) whose active children are type 0x68/0x69; caller func_800509EC
void func_80054A28(s32 *arg0) {
    s32 i;

    i = D_800E78A0 - 1;
    if (i >= 0) {
        do {
            if (((D_800E6A20_zako[i].flags.w >> 4) & 1) &&
                ((u32)(D_800E6A20_zako[i].type - 0x68) < 2U)) {
                *arg0 &= ~(1 << D_800E6A20_zako[D_800E6A20_zako[i].parent].spawner);
            }
            i--;
        } while (i >= 0);
    }
}
