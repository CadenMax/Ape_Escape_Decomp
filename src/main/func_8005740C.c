#include "ctx.h"
#include "player.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct_arg0;

extern Player D_800EC2A0_player;
extern void *D_800AF600;
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// calls func_800702E4(pos, &D_800AF600, 1, 0, pos - player XZ); only caller func_8005746C
void func_8005740C(Struct_arg0 *arg0) {
    s16 buf[3];

    buf[0] = arg0->unk0 - D_800EC2A0_player.posX;
    buf[1] = 0;
    buf[2] = arg0->unk4 - D_800EC2A0_player.posZ;
    func_800702E4(arg0, &D_800AF600, 1, 0, buf);
}
