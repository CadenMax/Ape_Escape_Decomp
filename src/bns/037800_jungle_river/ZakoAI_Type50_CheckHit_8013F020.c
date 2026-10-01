#include "ctx.h"
#include "zako.h"

extern s32 D_80143168_type4EHitCooldown;
extern s32 D_80143160_type4EPartHits;
extern Zako D_800E6A20_zako[];
extern u8 D_800B1D08_ringTemplate1[];
extern u16 D_800AE9D0_rand1;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type50_SpawnChipBurst_8013F354(Zako *, Zako *);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
void ZakoAI_Type50_CheckHit_8013F020(Zako *obj) {
    SVECTOR pos;
    SVECTOR r;
    s32 i;
    u16 t;

    if ((obj->contact >> 28) == 0xB && D_80143168_type4EHitCooldown == 0) {
        if (obj->unk8F == 0) {
            D_80143160_type4EPartHits |= 1;
        } else {
            D_80143160_type4EPartHits |= 2;
        }
        obj->hitFlash = 0x14;
        D_80143168_type4EHitCooldown = 10;
        Obj_PlaySE_80055424(obj, 0xB7);
        Zako_DisableCollision_80051E54(obj);
        ZakoAI_Type50_SpawnChipBurst_8013F354(obj, &D_800E6A20_zako[obj->parent]);
        func_800A3820(&r, 0, 8);
        r.vx = (u16)obj->posX;
        r.vy = (u16)obj->posY - 0x80;
        r.vz = (u16)obj->posZ;
        pos = r;
        Effect_Spawn_80069918(0x113, &pos);
        for (i = 0; i < 3; i++) {
            t = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = t;
            r.vx = (t >> 4) & 0xFF0;
            t = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = t;
            r.vy = (t >> 4) & 0xFF0;
            t = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = t;
            r.vz = (t >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, i, &r);
        }
    }
}
