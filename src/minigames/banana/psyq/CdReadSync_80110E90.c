#include "ctx.h"
#include "mini3_libcd.h"

extern CdReadState D_80117A2C_cdReadState;
extern s32 VSync(s32);
extern s32 LibCd_cd_read_retry_80110B0C(s32 retry);
extern void CdReady_8010DF94(s32, s32);

s32 CdReadSync_80110E90(s32 mode, s32 result) {
    s32 r;

    do {
        if (VSync(-1) > D_80117A2C_cdReadState.startTime + 0x4B0) {
            r = -1;
        } else if (D_80117A2C_cdReadState.remain < 0 || VSync(-1) > D_80117A2C_cdReadState.lastTime + 0x3C) {
            LibCd_cd_read_retry_80110B0C(1);
            r = D_80117A2C_cdReadState.sectors;
        } else {
            r = D_80117A2C_cdReadState.remain;
        }
    } while (mode == 0 && r > 0);

    CdReady_8010DF94(1, result);
    return r;
}
