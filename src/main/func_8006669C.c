#include "ctx.h"

extern struct {
    u8 pad0[0x19C];
    u16 unk19C;
    u16 pad1;
    u16 unk1A0;
} D_800E53E0;

extern struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
    s16 unk78;
} D_800EC2A0_player;

extern void func_80066088(u32 arg0);

void func_8006669C(void) {
    u32 t;
    D_800EC2A0_player.unk76 = 0;
    t = D_800E53E0.unk1A0;
    D_800EC2A0_player.unk74 = D_800E53E0.unk1A0;
    D_800EC2A0_player.unk78 = -(s16) D_800E53E0.unk19C;
    func_80066088(t);
}
