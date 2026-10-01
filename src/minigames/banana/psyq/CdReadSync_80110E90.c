#include "ctx.h"

typedef struct {
    s32 sectors;                        // sectors to read (CdRead arg, LIBCD.H)
    u8 pad4[0x14 - 0x4];
    s32 remain;                         // sectors left; -1 = error (CdReadSync result)
    s32 lastTime;                       // VSync count at the last sector (retry after 60)
    s32 startTime;                      // VSync count at the start (fail after 0x4B0)
} CdState;

extern CdState D_80117A2C_cdReadState;
extern s32 func_80110F90(s32);
extern void LibCd_cd_read_retry_80110B0C(s32);
extern void CdReady_8010DF94(s32, s32);

s32 CdReadSync_80110E90(s32 mode, s32 result) {
    s32 r;

    do {
        if (func_80110F90(-1) > D_80117A2C_cdReadState.startTime + 0x4B0) {
            r = -1;
        } else if (D_80117A2C_cdReadState.remain < 0 || func_80110F90(-1) > D_80117A2C_cdReadState.lastTime + 0x3C) {
            LibCd_cd_read_retry_80110B0C(1);
            r = D_80117A2C_cdReadState.sectors;
        } else {
            r = D_80117A2C_cdReadState.remain;
        }
    } while (mode == 0 && r > 0);
    CdReady_8010DF94(1, result);
    return r;
}
