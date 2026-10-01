#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 pad4[12];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16;
} Struct800F5AC0;

extern Struct800F5AC0 D_800F5AC0_msgWin;

void MsgWin_Open_8008DFCC(void) {
    D_800F5AC0_msgWin.unk16 = 0;
    D_800F5AC0_msgWin.unk0 = 1;
    D_800F5AC0_msgWin.unk2 = 0x1F0;
    D_800F5AC0_msgWin.unk10 = 0x80;
    D_800F5AC0_msgWin.unk12 = 1;
    D_800F5AC0_msgWin.unk14 = 0;
}
