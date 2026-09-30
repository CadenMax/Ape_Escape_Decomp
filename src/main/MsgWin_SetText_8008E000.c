#include "ctx.h"

typedef struct {
    char pad0[0x4];
    s32 unk4;
    s32 unk8;
    char pad12[0xA];
    u8 unk16;
} Struct800F5AC0;

extern Struct800F5AC0 D_800F5AC0_msgWin;

void MsgWin_SetText_8008E000(s32 arg0) {
    D_800F5AC0_msgWin.unk16 = 1;
    D_800F5AC0_msgWin.unk4 = arg0;
    D_800F5AC0_msgWin.unk8 = arg0;
}
