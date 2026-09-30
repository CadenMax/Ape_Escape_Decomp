#include "ctx.h"
#include "player.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct_arg0;

extern Player D_800EC2A0_player;
extern void *D_800AF600;
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// // Spawns the D_800AF600 effect template once (func_800702E4) at arg0, aimed away from the player in XZ; only caller func_8005746C (deflect sparks)
void func_8005740C(Struct_arg0 *arg0) {
    s16 buf[3];

    buf[0] = arg0->unk0 - D_800EC2A0_player.posX;
    buf[1] = 0;
    buf[2] = arg0->unk4 - D_800EC2A0_player.posZ;
    Effect_SpawnRings_800702E4(arg0, &D_800AF600, 1, 0, buf);
}
