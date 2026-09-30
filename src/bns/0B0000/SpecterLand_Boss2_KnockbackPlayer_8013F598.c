#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0xF];
    u8 unkF;
    u8 pad10[0x16];
    u16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} StructA;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    u8 pad28[4];
    s32 z;
} StructB;

extern StructA D_80144BE8_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_8014420C_knockbackRing[];
extern u8 D_800B4E48_playerBodyPoint[];

extern s32 func_80030200(SVECTOR *a, SVECTOR *b);
extern void Effect_SpawnRings_800702E4(SVECTOR *a, void *b, s32 c, s32 d, s32 e);
extern void Effect_Spawn_80069918(s32 a, void *b);
extern void Sound_PlaySE_800878D0(s32 a);

void SpecterLand_Boss2_KnockbackPlayer_8013F598(StructB *self) {
    SVECTOR delta;
    SVECTOR ringPos;
    s32 dx;
    s32 dz;
    s32 nz;
    s16 cnt;

    if (D_80144BE8_bossCtl.unk26 != 0) {
        dx = D_80144BE8_bossCtl.unk28;
        dz = D_80144BE8_bossCtl.unk2C;
        D_80144BE8_bossCtl.unk26--;
        D_800EC2A0_player.posX += dx;
        nz = D_800EC2A0_player.posZ + dz;
        D_800EC2A0_player.posZ = nz;
        D_80144BE8_bossCtl.unk28 = dx * 7 / 8;
        D_80144BE8_bossCtl.unk2C = dz * 7 / 8;
        if (nz < 0x73A) {
            D_800EC2A0_player.posZ = 0x73A;
        }
    }
    delta.vx = D_800EC2A0_player.posX - self->x;
    delta.vy = 0;
    delta.vz = D_800EC2A0_player.posZ - self->z;
    if (D_80144BE8_bossCtl.unk26 == 0 && func_80030200(&delta, &delta) <= 0x70E3F) {
        cnt = 0x14;
        if (D_80144BE8_bossCtl.unkF == 1) {
            cnt = 4;
        }
        D_80144BE8_bossCtl.unk26 = cnt;
        D_80144BE8_bossCtl.unk2A = 0;
        D_80144BE8_bossCtl.unk28 = delta.vx / 20;
        D_80144BE8_bossCtl.unk2C = delta.vz / 20;
        if (D_80144BE8_bossCtl.unkF == 0) {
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
