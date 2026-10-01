#include "ctx.h"
#include "player.h"

typedef struct Thing {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Thing;

extern s8 D_800E78AC_zakoValue2;
extern Player D_800EC2A0_player;

extern void func_80030200(SVECTOR *a, SVECTOR *b);
extern void Weapon_Spawn_80059324(SVECTOR *a, Thing *b, s32 c, SVECTOR *d);

void ZakoAI_Type06_ShootAtPlayer_8014105C(Thing *z, s32 yOfs, s32 fwd) {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR *p;
    s32 speed;
    s32 dx;
    s32 dz;

    speed = 0x20;
    if (D_800E78AC_zakoValue2 != 0) {
        speed = D_800E78AC_zakoValue2;
    }
    dir.vx = D_800EC2A0_player.posX - z->unk24;
    p = &dir;
    dir.vy = yOfs + (D_800EC2A0_player.posY - (z->unk28 + 0x80));
    dir.vz = D_800EC2A0_player.posZ - z->unk2C;
    func_80030200(p, p);
    dir.vx = dir.vx / speed;
    dir.vy = dir.vy / speed;
    dir.vz = dir.vz / speed;
    dx = z->unk60 * (s16)fwd;
    dz = z->unk64 * (s16)fwd;
    pos.vx = z->unk24 + (dx >> 12);
    pos.vy = z->unk28 - yOfs;
    pos.vz = z->unk2C + (dz >> 12);
    Weapon_Spawn_80059324(&pos, z, 2, p);
}
