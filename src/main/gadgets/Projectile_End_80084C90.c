#include "ctx.h"

typedef struct Unk8005815CSub Unk8005815CSub;

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Unk84D64 {
    u8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    u8 flags;                           // low nibble motion (1 = gravity added to velY); & 0x60 surface response (0 = step back and end, 0x20 = velY * -7/8, else velY / -2 and velX/velZ halved); 0x10 trail on (Projectile_SetTrail)
    u8 life;                            // frames left; 0 ends the projectile with reason 2
    u8 unk3;
    void (*onEnd)(struct Unk84D64 *, s32); // end callback (p, reason): 0 hit (contact 6 or 0xB), 1 room surface (contact 0xA, written by Collision_UpdateAttack after Collision_QuerySurface), 2 life ran out
    s32 owner;                          // collision owner of the projectile's shape
    Unk8005815CSub *shape;              // this frame's collision shape (Collision_AllocShape), 0 after Projectile_End
    Vec8 *pos;                          // position vector passed to Projectile_Set (the shot's or weapon's own position), moved by the velocity each frame
    Vec8 dir;                           // unit direction of the velocity, copied into the collision shape
    s16 velX;                           // velocity
    s16 velY;                           // velocity
    s16 velZ;                           // velocity
    s8 gravity;                         // added to velY each frame in motion mode 1 (y grows down); after a surface bounce, velY above -gravity ends the projectile
    u8 trailTexture;                    // trail strip texture: index into D_800B1C58_stripTextures (8-byte entries)
    u8 trailWidth;                      // trail strip width (Effect_DrawStrip's k)
    u8 trailLength;                     // trail length: the strip runs from pos back along -dir * trailLength >> 8
    u16 unk26;
    u16 area;                           // last Room_AreaAt result; entering area kind (>> 12) 1 (water, as Player_IsUnderwater) spawns effect 0x100 at the surface, plays SE 0x72 and halves the velocity
    s16 unk2A;                          // probably the hit kind/strength the shape passes on: copied to the collision shape's unk24
    s16 collFlags;                      // copied into the collision shape's flags each frame
    s16 unk2E;
    s16 radius;                         // collision radius (0x40 by default)
    s16 endEffect;                      // Effect_Spawn id at pos when the projectile ends with reason 0 or 1 (Projectile_HitEffect; Projectile_SetHitEffect's first argument)
} Unk84D64;

void Projectile_End_80084C90(Unk84D64 *p, s32 reason) {
    if (p->onEnd != 0) {
        p->onEnd(p, reason);
    }
    p->state = 1;
    p->shape = 0;
}
