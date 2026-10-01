#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x20];
    u32 unk2C;
} Entry;

extern void Effect_Hit_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void *Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, void *);
extern void ZakoAI_Type71_Explode_8013FC78(Zako *);
extern void ZakoAI_Type71_Wreck_8013FCB4(Zako *);

s32 ZakoAI_Type71_CheckSpikeHit_8013FD00(Zako *z) {
    SVECTOR pos;
    Entry *entry = (Entry *)z->hit[0];

    if (entry->unk2C >> 28 != 0xB) {
        return 0;
    }
    if (z->hitFlash != 0) {
        return 0;
    }
    pos.vx = entry->unk0;
    pos.vy = entry->unk4;
    pos.vz = entry->unk8;
    Effect_Hit_8006B42C(&pos);
    Obj_PlaySE_80055424(z, 0x15);
    Obj_PlaySE_80055424(z, 0xB9);
    z->hitFlash = 0x14;
    if (Zako_TakeDamage_800525C0(z, Collision_GetShape_800721D0((u16)entry->unk2C & 0xFFF))) {
        ZakoAI_Type71_Explode_8013FC78(z);
        ZakoAI_Type71_Wreck_8013FCB4(z);
    }
    return 1;
}
