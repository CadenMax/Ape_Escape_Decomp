#include "ctx.h"

extern u32 D_800E3950_cd;
extern void Cd_Flush_80012964(s32);

s32 Cd_StopXA_8001231C(void) {
    if (D_800E3950_cd & 0x10000) {
        D_800E3950_cd = 0x50000;
        Cd_Flush_80012964(0);
    }
    return 0;
}
