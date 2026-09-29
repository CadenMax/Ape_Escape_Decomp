#include "ctx.h"

typedef struct UnkStruct800EC0D0 {
    s32 unk0;
    s32 gravt;
    s32 jump1;
    s32 jump2;
    s32 jump3;
    s32 jump4;
    s32 flyT;
    s32 tobim;
    s32 jumpm;
    s32 runsp;
    s32 jusp1;
    s32 jusp2;
    s32 jusp3;
    s32 tobup;
    s32 tobjp;
    s32 tobnp;
    s32 tobdm;
    s32 toblt;
} UnkStruct800EC0D0;

extern UnkStruct800EC0D0 D_800EC0D0_kakeruParams;

// Resets Spike's movement tuning D_800EC0D0_kakeruParams to its defaults
// (gravt 173, jump1 -1650, ... toblt 2650). It is the callback of the "VRSN."
// item in the developer menu's KAKERU window; the field names are that window's
// labels (see docs/debug-menus.md).
s32 Kakeru_DefaultParams_8005CAA4(void) {
    D_800EC0D0_kakeruParams.gravt = 0xAD;
    D_800EC0D0_kakeruParams.jump1 = -0x672;
    D_800EC0D0_kakeruParams.jump2 = -0x29E;
    D_800EC0D0_kakeruParams.jump3 = -0x690;
    D_800EC0D0_kakeruParams.jump4 = 0x500;
    D_800EC0D0_kakeruParams.flyT = 1;
    D_800EC0D0_kakeruParams.tobim = 0xC8;
    D_800EC0D0_kakeruParams.jumpm = 0x780;
    D_800EC0D0_kakeruParams.runsp = 0x3F2;
    D_800EC0D0_kakeruParams.jusp1 = 0x64;
    D_800EC0D0_kakeruParams.jusp2 = 0x50;
    D_800EC0D0_kakeruParams.jusp3 = 0x3C;
    D_800EC0D0_kakeruParams.tobup = -0x76C;
    D_800EC0D0_kakeruParams.tobjp = -0x15AE;
    D_800EC0D0_kakeruParams.tobnp = -0x1158;
    D_800EC0D0_kakeruParams.tobdm = -0x78;
    D_800EC0D0_kakeruParams.toblt = 0xA5A;
    return 1;
}
