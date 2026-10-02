#include "ctx.h"

typedef struct Unk80084B98 {
    u8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    u8 flags;                           // low nibble motion (1 = gravity added to velY); & 0x60 surface response (0 = step back and end, 0x20 = velY * -7/8, else velY / -2 and velX/velZ halved); 0x10 trail on (Projectile_SetTrail)
    u8 life;                            // frames left; 0 ends the projectile with reason 2
    u8 unk3; // 0x03
    s32 onEnd;                          // end callback (p, reason): 0 hit (contact 6 or 0xB), 1 room surface (contact 0xA, written by Collision_UpdateAttack after Collision_QuerySurface), 2 life ran out
    s32 owner;                          // collision owner of the projectile's shape
    s32 shape;                          // this frame's collision shape (Collision_AllocShape), 0 after Projectile_End
    u8 unk10[0x16]; // 0x10
    u8 hitSE;                           // SE played at pos when the projectile ends with reason 0 (a hit, contact 6 or 0xB); 0xFF = none (Projectile_HitEffect)
    u8 surfaceSE;                       // SE played at pos when the projectile ends with reason 1 (a room-surface contact, 0xA); 0xFF = none (Projectile_HitEffect)
    s16 area;                           // last Room_AreaAt result; entering area kind (>> 12) 1 (water, as Player_IsUnderwater) spawns effect 0x100 at the surface, plays SE 0x72 and halves the velocity
    s16 unk2A;                          // probably the hit kind/strength the shape passes on: copied to the collision shape's unk24
    s16 collFlags;                      // copied into the collision shape's flags each frame
    s16 unk2E; // 0x2E
    s16 radius;                         // collision radius (0x40 by default)
    s16 endEffect;                      // Effect_Spawn id at pos when the projectile ends with reason 0 or 1 (Projectile_HitEffect; Projectile_SetHitEffect's first argument)
} Unk80084B98;

extern Unk80084B98 D_800F5440_projectiles[32];

Unk80084B98 *Projectile_Alloc_80084B98(void) {
    s32 i;
    Unk80084B98 *p;

    for (i = 0; i < 0x20; i++) {
        p = &D_800F5440_projectiles[i];
        if (p->state == 0) {
            p->onEnd = 0;
            p->flags = 0;
            p->life = 0x80;
            p->unk3 = 0;
            p->state = 3;
            p->owner = 0;
            p->shape = 0;
            p->unk2A = 1;
            p->collFlags = 0x200;
            p->radius = 0x40;
            p->surfaceSE = 0xFF;
            p->hitSE = 0xFF;
            return p;
        }
    }
    return 0;
}
