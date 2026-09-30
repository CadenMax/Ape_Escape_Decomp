#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct80066900;

extern Player D_800EC2A0_player;
extern u8 D_800EC38E;

extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetState_80064268(s32 arg0);

void func_80066900(Struct80066900 *arg0) {
    s32 temp;

    if (D_800EC2A0_player.cookies > 0) {
        temp = (D_800EC2A0_player.dir.vx * arg0->unk0) + (D_800EC2A0_player.dir.vz * arg0->unk4);
        if (D_800EC2A0_player.velY < 0) {
            D_800EC2A0_player.velY = 0;
        }
        Sound_PlaySE_800878D0(0x2B);
        if (temp > 0) {
            Player_SetState_80064268(0x2F);
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk120 / 4;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk128 / 4;
        } else {
            Player_SetState_80064268(0x42);
            D_800EC2A0_player.unk120 = D_800EC2A0_player.unk120 / 2;
            D_800EC2A0_player.unk128 = D_800EC2A0_player.unk128 / 2;
        }
        D_800EC38E = 0;
    }
}
