#include "ctx.h"
extern u8 D_80114924_debugFontTim[];
extern u8 D_80115344_debugFontTim2[];
extern void Banana_LoadTim_801019F8();

void Banana_LoadDebugFont_80100F40() {
    s32 y;
    Banana_LoadTim_801019F8(D_80114924_debugFontTim, 0x180, y = 0x1F0, 0x300, 0x1F0, 0);
    Banana_LoadTim_801019F8(D_80115344_debugFontTim2, 0x1E3, y, 0x300, 0x1F0, 0);
}
