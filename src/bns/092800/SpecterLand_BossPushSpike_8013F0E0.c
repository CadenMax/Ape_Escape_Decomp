#include "ctx.h"
#include "player.h"

typedef struct Unk80141880 {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk80141880;

extern Unk80141880 D_80141880_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_800B4E48_playerBodyPoint;
extern u8 D_80141640_fxScripts;

extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);

void SpecterLand_BossPushSpike_8013F0E0(void) {
    s32 x;
    s32 y;

    if (D_80141880_bossCtl.unk2 != 0) {
        x = D_80141880_bossCtl.unk4;
        y = D_80141880_bossCtl.unk8;
        D_80141880_bossCtl.unk2--;
        D_800EC2A0_player.moveX = x;
        D_800EC2A0_player.moveZ = y;
        if (D_800EC2A0_player.posZ >= -0xC3F) {
            D_800EC2A0_player.posZ = -0xC40;
        }
        if (D_800EC2A0_player.posZ < -0x1FA4) {
            D_800EC2A0_player.posZ = -0x1FB8;
        }
        D_80141880_bossCtl.unk4 = (x * 7) / 8;
        D_80141880_bossCtl.unk8 = (y * 7) / 8;
        Effect_SpawnFrom_8006974C(0xCE, &D_800B4E48_playerBodyPoint, &D_80141640_fxScripts, 0);
    }
}
