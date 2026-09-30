#include "ctx.h"
#include "player.h"

typedef struct Unk8013F694_Obj {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk8013F694_Obj;

typedef struct Unk801408C0 {
    u8 pad0[0x1A];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk801408C0;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Unk801408C0 D_801408C0_bossCtl;
extern Player D_800EC2A0_player;
extern u8 D_801403F4_knockbackRing;

extern void func_80030200(Vec3s *, Vec3s *);
extern void Effect_Spawn_80069918(s32, Vec3s *, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Boss1_RumbleStrong_8013D000(void);

// // D_800AF430_zakoHandlers[0] also holds 0x8013F694; that entry belongs to Dinosaur Valley (bns.033000), not to this function.
void SpecterLand_Boss1_KnockbackPlayer_8013F694(Unk8013F694_Obj *arg0, s32 arg1) {
    Vec3s sp18;
    s32 x;
    s32 y;
    s32 z;
    s32 tmp;

    if (D_801408C0_bossCtl.unk1A == 0) {
        sp18.x = D_800EC2A0_player.posX - arg0->unk24;
        sp18.y = 0;
        sp18.z = D_800EC2A0_player.posZ - arg0->unk2C;
        func_80030200(&sp18, &sp18);
        x = sp18.x / arg1;
        y = sp18.y / arg1;
        z = sp18.z / arg1;
        D_801408C0_bossCtl.unk1A = 0x14;
        tmp = (u16)D_800EC2A0_player.posX;
        sp18.x = tmp;
        sp18.y = D_800EC2A0_player.posY - 0x80;
        tmp = (u16)D_800EC2A0_player.posZ;
        sp18.z = tmp;
        D_801408C0_bossCtl.unk1C = x;
        D_801408C0_bossCtl.unk1E = y;
        D_801408C0_bossCtl.unk20 = z;
        Effect_Spawn_80069918(0x112, &sp18, tmp, y);
        sp18.x = arg0->unk24;
        sp18.y = D_800EC2A0_player.posY;
        sp18.z = arg0->unk2C;
        Effect_SpawnRings_800702E4(&sp18, &D_801403F4_knockbackRing, 1, 0, 0);
        Camera_Shake_80048A20(0);
        Sound_PlaySE_800878D0(0x82);
        Sound_PlaySE_800878D0(0x4B);
        SpecterLand_Boss1_RumbleStrong_8013D000();
    }
}
