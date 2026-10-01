#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;
extern char D_801363E8[];
extern char D_801363FC[];
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0(char *, ...);
extern s32 Sound_PlaySE_800878D0(s32);

s32 func_80136350(s32 arg0) {
    DebugText_SetPos_8008C4A0(0x82, 0x46);
    DebugText_Printf_8008C7D0(D_801363E8, arg0);
    DebugText_SetPos_8008C4A0(0x82, 0xD2);
    DebugText_Printf_8008C7D0(D_801363FC);
    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        Sound_PlaySE_800878D0(2);
        return -1;
    }
    return 0;
}
