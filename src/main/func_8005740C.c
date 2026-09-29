#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct_arg0;

typedef struct {
    u8 pad24[0x24];
    u16 unk24;
    u8 pad2C[0x2C - 0x24 - 2];
    u16 unk2C;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0_player;
extern void *D_800AF600;
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

void func_8005740C(Struct_arg0 *arg0) {
    s16 buf[3];

    buf[0] = arg0->unk0 - D_800EC2A0_player.unk24;
    buf[1] = 0;
    buf[2] = arg0->unk4 - D_800EC2A0_player.unk2C;
    func_800702E4(arg0, &D_800AF600, 1, 0, buf);
}
