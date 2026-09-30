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

extern s8 D_800E78AC;
extern Player D_800EC2A0_player;

extern void func_80030200(SVECTOR *a, SVECTOR *b);
extern void Weapon_Spawn_80059324(SVECTOR *a, Thing *b, s32 c, SVECTOR *d);

void ZakoAI_Type06_ShootAtPlayer_8014105C(Thing *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR *p;
    s32 var_s1;
    s32 dx;
    s32 dz;

    var_s1 = 0x20;
    if (D_800E78AC != 0) {
        var_s1 = D_800E78AC;
    }
    sp18.vx = D_800EC2A0_player.posX - arg0->unk24;
    p = &sp18;
    sp18.vy = arg1 + (D_800EC2A0_player.posY - (arg0->unk28 + 0x80));
    sp18.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    func_80030200(p, p);
    sp18.vx = sp18.vx / var_s1;
    sp18.vy = sp18.vy / var_s1;
    sp18.vz = sp18.vz / var_s1;
    dx = arg0->unk60 * (s16)arg2;
    dz = arg0->unk64 * (s16)arg2;
    sp10.vx = arg0->unk24 + (dx >> 12);
    sp10.vy = arg0->unk28 - arg1;
    sp10.vz = arg0->unk2C + (dz >> 12);
    Weapon_Spawn_80059324(&sp10, arg0, 2, p);
}
