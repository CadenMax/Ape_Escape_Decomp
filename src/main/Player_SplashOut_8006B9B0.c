#include "ctx.h"
#include "player.h"

typedef struct UnkBAE38 {
    u8 unk0;
    u8 unk1;
} UnkBAE38;

extern Player D_800EC2A0_player;
extern UnkBAE38 D_800BAE38_waterFx;
extern u16 D_800BAE3C;

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Player_SplashOut_8006B9B0(void) {
    SVECTOR sp10;
    s32 var_v0;
    s32 var_a0;

    sp10.vx = D_800EC2A0_player.posX;
    sp10.vy = D_800BAE3C;
    sp10.vz = D_800EC2A0_player.posZ;
    Effect_Spawn_80069918(0x101, &sp10);
    var_v0 = D_800EC2A0_player.moveY;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    var_a0 = 0x74;
    if ((var_v0 >= 0x11) && ((D_800EC2A0_player.groundY - D_800EC2A0_player.posY) < 0xC0)) {
        var_a0 = 0x9D;
    }
    Sound_PlaySE_800878D0(var_a0);
    D_800BAE38_waterFx.unk1 = 0x34;
    D_800BAE38_waterFx.unk0 = 0;
}
