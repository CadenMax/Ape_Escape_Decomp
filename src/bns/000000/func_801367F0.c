#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct801367F0_Params;

// The draw buffers seen from the start of D_800EC410, down to DISPENV.disp.y.
typedef struct {
    u8 pad[0x6E];
    s16 dispY;
    u8 pad70[0x4008];
} DispView;

extern Game D_800EC410;
extern void func_80028A58(Struct801367F0_Params *arg0, s32 arg1, s32 arg2);

void func_801367F0(void) {
    Struct801367F0_Params sp10;
    Struct801367F0_Params sp18;

    sp18.unk0 = 0;
    sp18.unk2 = ((DispView *)&D_800EC410)[D_800EC410.bufIdx].dispY;
    sp18.unk4 = 0x180;
    sp18.unk6 = 0x100;
    sp10 = sp18;
    func_80028A58(&sp10, 0, ((DispView *)&D_800EC410)[D_800EC410.bufIdx ^ 1].dispY);
}
