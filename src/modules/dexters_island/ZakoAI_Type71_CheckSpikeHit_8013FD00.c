#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x;                              // 0x00 CollisionShape.x
    s32 y;                              // 0x04 CollisionShape.y
    s32 z;                              // 0x08 CollisionShape.z
    u8 padC[0x20];
    u32 contact;                        // 0x2C CollisionShape.contact
} Entry;

extern void Effect_Hit_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void *Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, void *);
extern void ZakoAI_Type71_BreakApart_8013FC78(Zako *);
extern void ZakoAI_Type71_Wreck_8013FCB4(Zako *);

s32 ZakoAI_Type71_CheckSpikeHit_8013FD00(Zako *z) {
    SVECTOR pos;
    Entry *entry = (Entry *)z->hit[0];

    if (entry->contact >> 28 != 0xB) {
        return 0;
    }

    if (z->hitFlash != 0) {
        return 0;
    }

    pos.vx = entry->x;
    pos.vy = entry->y;
    pos.vz = entry->z;
    Effect_Hit_8006B42C(&pos);
    Obj_PlaySE_80055424(z, 0x15);
    Obj_PlaySE_80055424(z, 0xB9);
    z->hitFlash = 0x14;

    if (Zako_TakeDamage_800525C0(z, Collision_GetShape_800721D0((u16)entry->contact & 0xFFF))) {
        ZakoAI_Type71_BreakApart_8013FC78(z);
        ZakoAI_Type71_Wreck_8013FCB4(z);
    }

    return 1;
}
