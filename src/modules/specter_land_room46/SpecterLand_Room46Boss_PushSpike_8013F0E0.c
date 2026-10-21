#include "ctx.h"
#include "player.h"
#include "room46boss.h"

extern Room46BossCtl D_80141880_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_800B4E48_playerBodyPoint;
extern u8 D_80141640_effectScripts[];

extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);

void SpecterLand_Room46Boss_PushSpike_8013F0E0(void) {
    s32 x;
    s32 y;

    if (D_80141880_bossCtl.pushTime != 0) {
        x = D_80141880_bossCtl.pushX;
        y = D_80141880_bossCtl.pushZ;
        D_80141880_bossCtl.pushTime--;
        D_800EC2A0_player.moveX = x;
        D_800EC2A0_player.moveZ = y;

        if (D_800EC2A0_player.posZ >= -0xC3F) {
            D_800EC2A0_player.posZ = -0xC40;
        }

        if (D_800EC2A0_player.posZ < -0x1FA4) {
            D_800EC2A0_player.posZ = -0x1FB8;
        }

        D_80141880_bossCtl.pushX = (x * 7) / 8;
        D_80141880_bossCtl.pushZ = (y * 7) / 8;
        Effect_SpawnFrom_8006974C(0xCE, &D_800B4E48_playerBodyPoint, D_80141640_effectScripts, 0);
    }
}
