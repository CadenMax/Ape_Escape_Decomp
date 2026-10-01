#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x14 - 0x4];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} CdState;

extern CdState D_80117A2C_cdReadState;
extern s32 func_80110F90(s32);
extern void LibCd_cd_read_retry_80110B0C(s32);
extern void CdReady_8010DF94(s32, s32);

s32 CdReadSync_80110E90(s32 mode, s32 result) {
    s32 r;

    do {
        if (func_80110F90(-1) > D_80117A2C_cdReadState.unk1C + 0x4B0) {
            r = -1;
        } else if (D_80117A2C_cdReadState.unk14 < 0 || func_80110F90(-1) > D_80117A2C_cdReadState.unk18 + 0x3C) {
            LibCd_cd_read_retry_80110B0C(1);
            r = D_80117A2C_cdReadState.unk0;
        } else {
            r = D_80117A2C_cdReadState.unk14;
        }
    } while (mode == 0 && r > 0);
    CdReady_8010DF94(1, result);
    return r;
}
