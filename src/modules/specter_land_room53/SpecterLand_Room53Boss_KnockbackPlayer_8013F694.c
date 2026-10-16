#include "ctx.h"
#include "room53boss.h"
#include "player.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Room53BossCtl D_801408C0_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_801403F4_knockbackRing;

extern void VectorNormalSS(Vec3s *, Vec3s *);
extern void Effect_Spawn_80069918(s32, Vec3s *, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Room53Boss_RumbleStrong_8013D000(void);

// D_800AF430_zakoHandlers[0] also holds 0x8013F694; that entry belongs to Dinosaur Valley (bns.033000), not to this function.
void SpecterLand_Room53Boss_KnockbackPlayer_8013F694(Room53BossPart *self, s32 div) {
    Vec3s v;
    s32 x;
    s32 y;
    s32 z;
    s32 tmp;

    if (D_801408C0_bossCtl.knockTimer == 0) {
        v.x = D_800EC2A0_player.posX - (u16)self->posX;
        v.y = 0;
        v.z = D_800EC2A0_player.posZ - (u16)self->posZ;
        VectorNormalSS(&v, &v);
        x = v.x / div;
        y = v.y / div;
        z = v.z / div;
        D_801408C0_bossCtl.knockTimer = 0x14;
        tmp = (u16)D_800EC2A0_player.posX;
        v.x = tmp;
        v.y = D_800EC2A0_player.posY - 0x80;
        tmp = (u16)D_800EC2A0_player.posZ;
        v.z = tmp;
        D_801408C0_bossCtl.knockX = x;
        D_801408C0_bossCtl.knockY = y;
        D_801408C0_bossCtl.knockZ = z;
        Effect_Spawn_80069918(0x112, &v, tmp, y);
        v.x = (u16)self->posX;
        v.y = D_800EC2A0_player.posY;
        v.z = (u16)self->posZ;
        Effect_SpawnRings_800702E4(&v, &D_801403F4_knockbackRing, 1, 0, 0);
        Camera_Shake_80048A20(0);
        Sound_PlaySE_800878D0(0x82);
        Sound_PlaySE_800878D0(0x4B);
        SpecterLand_Room53Boss_RumbleStrong_8013D000();
    }
}
