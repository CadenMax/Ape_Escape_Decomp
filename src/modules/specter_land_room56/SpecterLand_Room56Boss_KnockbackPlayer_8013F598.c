#include "ctx.h"
#include "room56boss.h"
#include "player.h"

extern Room56BossCtl D_80144BE8_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_8014420C_knockbackRing[];
extern u8 D_800B4E48_playerBodyPoint[];

extern s32 VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void Effect_SpawnRings_800702E4(SVECTOR *a, void *b, s32 c, s32 d, s32 e);
extern void Effect_Spawn_80069918(s32 a, void *b);
extern void Sound_PlaySE_800878D0(s32 a);

void SpecterLand_Room56Boss_KnockbackPlayer_8013F598(Room56BossPart *self) {
    SVECTOR delta;
    SVECTOR ringPos;
    s32 dx;
    s32 dz;
    s32 nz;
    s16 cnt;

    if (D_80144BE8_bossCtl.knockTimer != 0) {
        dx = D_80144BE8_bossCtl.knockX;
        dz = D_80144BE8_bossCtl.knockZ;
        D_80144BE8_bossCtl.knockTimer--;
        D_800EC2A0_player.posX += dx;
        nz = D_800EC2A0_player.posZ + dz;
        D_800EC2A0_player.posZ = nz;
        D_80144BE8_bossCtl.knockX = dx * 7 / 8;
        D_80144BE8_bossCtl.knockZ = dz * 7 / 8;

        if (nz < 0x73A) {
            D_800EC2A0_player.posZ = 0x73A;
        }
    }

    delta.vx = D_800EC2A0_player.posX - self->posX;
    delta.vy = 0;
    delta.vz = D_800EC2A0_player.posZ - self->posZ;

    if (D_80144BE8_bossCtl.knockTimer == 0 && VectorNormalSS(&delta, &delta) <= 0x70E3F) {
        cnt = 0x14;

        if (D_80144BE8_bossCtl.phase == 1) {
            cnt = 4;
        }

        D_80144BE8_bossCtl.knockTimer = cnt;
        D_80144BE8_bossCtl.knockY = 0;
        D_80144BE8_bossCtl.knockX = delta.vx / 20;
        D_80144BE8_bossCtl.knockZ = delta.vz / 20;

        if (D_80144BE8_bossCtl.phase == 0) {
            ringPos.vy = -0x3000;
            ringPos.vx = 0;
            ringPos.vz = 0x10B8;
            Effect_SpawnRings_800702E4(&ringPos, D_8014420C_knockbackRing, 1, 0, 0);
            Effect_Spawn_80069918(0x112, D_800B4E48_playerBodyPoint);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0x4B);
        }
    }
}
