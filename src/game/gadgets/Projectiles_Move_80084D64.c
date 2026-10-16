#include "ctx.h"

typedef struct Vec8 {
    s16 vx;                             // SVECTOR component
    s16 vy;                             // SVECTOR component
    s16 vz;                             // SVECTOR component
    s16 unk6;
} Vec8;

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    Vec8 unk18;                         // set to the projectile's unit direction here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (collision flags)
    s16 node;                           // CollisionShape.node (node index)
    s16 life;                           // CollisionShape.life (attack life)
    u32 contact;                        // CollisionShape.contact ((hitter type << 28) | node)
} Unk8005815CSub;

typedef struct Unk84D64 {
    u8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    u8 flags;                           // low nibble motion (1 = gravity added to velY); & 0x60 surface response (0 = step back and end, 0x20 = velY * -7/8, else velY / -2 and velX/velZ halved); 0x10 trail on (Projectile_SetTrail)
    u8 life;                            // frames left; 0 ends the projectile with reason 2
    u8 unk3;
    s32 onEnd;                          // end callback (p, reason): 0 hit (contact 6 or 0xB), 1 room surface (contact 0xA, written by Collision_UpdateAttack after Collision_QuerySurface), 2 life ran out
    s32 owner;                          // collision owner of the projectile's shape
    Unk8005815CSub *shape;              // this frame's collision shape (Collision_AllocShape), 0 after Projectile_End
    Vec8 *pos;                          // position vector passed to Projectile_Set (the player shot's or enemy shot's own position), moved by the velocity each frame
    Vec8 dir;                           // unit direction of the velocity, copied into the collision shape
    s16 velX;                           // velocity
    s16 velY;                           // velocity
    s16 velZ;                           // velocity
    s8 gravity;                         // added to velY each frame in motion mode 1 (y grows down); after a surface bounce, velY above -gravity ends the projectile
    u8 trailTexture;                    // trail strip texture: index into D_800B1C58_stripTextures (8-byte entries)
    u8 trailWidth;                      // trail strip width (Effect_DrawStrip's k)
    u8 trailLength;                     // trail length: the strip runs from pos back along -dir * trailLength >> 8
    u16 unk26;
    u16 area;                           // last Room_AreaAt result; entering area kind (>> 12) 1 (water, as in Player_UpdateWaterEffects) spawns effect 0x100 at the surface, plays SE 0x72 and halves the velocity
    s16 unk2A;                          // copied to the collision shape's unk24 (1 by default)
    s16 collFlags;                      // copied into the collision shape's flags each frame
    s16 unk2E;
    s16 radius;                         // collision radius (0x40 by default)
    s16 endEffect;                      // Effect_Spawn id at pos when the projectile ends with reason 0 or 1 (Projectile_HitEffect; Projectile_SetHitEffect's first argument)
} Unk84D64;

typedef struct Scratch3D4 {
    u8 unk0[0xA];
    u16 y;                              // area box y (its base; y grows down)
    u8 unkC[4];
    u16 sizeY;                          // area box sizeY
} Scratch3D4;

extern Unk84D64 D_800F5440_projectiles[32];
extern u8 D_800B1C58_stripTextures[];

extern void Projectile_End_80084C90(Unk84D64 *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void memset(void *, s32, s32);
extern void VectorNormalSS(void *, void *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern void Effect_DrawStrip_8006F430(Vec8 *, s32, u8 *, s32);

void Projectiles_Move_80084D64(void) {
    Vec8 splash;
    Vec8 tmp;
    Vec8 trailEnd;
    Vec8 prevPos;
    Scratch3D4 *sc;
    Unk84D64 *p;
    Vec8 *pos;
    s32 i;
    s32 type;
    s32 mode;
    s32 kind;
    u16 res;

    i = 0;
    sc = (Scratch3D4 *)0x1F8003D4;
    for (; i < 32; i++) {
        p = &D_800F5440_projectiles[i];
        if (p->state == 0) {
            continue;
        }
        if ((u32)(p->state - 1) < 2) {
            p->state = 0;
            continue;
        }
        p->life = p->life - 1;
        if (p->life == 0) {
            Projectile_End_80084C90(p, 2);
            p->state = 2;
            continue;
        }
        if (p->shape != 0) {
            type = p->shape->contact >> 28;
            if (type == 6 || type == 0xB) {
                Projectile_End_80084C90(p, 0);
                continue;
            }
            if (type == 0xA) {
                mode = p->flags & 0x60;
                if (mode == 0) {
                    p->pos->vx -= p->velX;
                    p->pos->vy -= p->velY;
                    p->pos->vz -= p->velZ;
                    Projectile_End_80084C90(p, 1);
                    continue;
                }
                if (p->velY > 0) {
                    if (mode == 0x20) {
                        p->velY = p->velY * -7 / 8;
                    } else {
                        p->velY = -p->velY / 2;
                        p->velX = p->velX / 2;
                        p->velZ = p->velZ / 2;
                    }
                }
                if (-p->gravity < p->velY) {
                    Projectile_End_80084C90(p, 1);
                    continue;
                }
                if (p->velY < -0x14) {
                    Sound_PlaySE_800878D0(0x51);
                    Effect_Spawn_80069918(4, p->pos);
                }
            }
        }
        pos = p->pos;
        res = Room_AreaAt_80079858(pos->vx, pos->vy, pos->vz);
        kind = res >> 12;
        if (kind == 1 && (p->area >> 12) != kind) {
            memset(&tmp, 0, 8);
            tmp.vx = pos->vx;
            tmp.vy = sc->y - sc->sizeY;
            tmp.vz = pos->vz;
            splash = tmp;
            Effect_Spawn_80069918(0x100, &splash);
            p->velX = p->velX / 2;
            p->velY = p->velY / 2;
            p->velZ = p->velZ / 2;
            Sound_PlaySE_800878D0(0x72);
        }
        p->area = res;
        switch (p->flags & 0xF) {
        case 0:
        default:
            pos->vx += p->velX;
            pos->vy += p->velY;
            pos->vz += p->velZ;
            break;
        case 1:
            pos->vx += p->velX;
            pos->vy += p->velY;
            pos->vz += p->velZ;
            p->velY += p->gravity;
            break;
        }
        p->dir.vx = p->velX;
        p->dir.vy = p->velY;
        p->dir.vz = p->velZ;
        VectorNormalSS(&p->dir, &p->dir);
        p->shape = Collision_AllocShape_80072280();
        if (p->shape != 0) {
            p->shape->unk18 = p->dir;
            p->shape->x = pos->vx;
            p->shape->y = pos->vy;
            p->shape->z = pos->vz;
            p->shape->radius = p->radius;
            p->shape->unk24 = p->unk2A;
            p->shape->flags = p->collFlags;
            Collision_Set_80071EA4(7, p->shape, p->owner);
        }
        if (p->flags & 0x10) {
            // prevPos is never read, but the original performs this copy; needed for the byte match
            prevPos = *pos;
            VectorNormalSS(&p->velX, &trailEnd);
            trailEnd.vx = pos->vx + ((-trailEnd.vx * p->trailLength) >> 8);
            trailEnd.vy = pos->vy + ((-trailEnd.vy * p->trailLength) >> 8);
            trailEnd.vz = pos->vz + ((-trailEnd.vz * p->trailLength) >> 8);
            Effect_DrawStrip_8006F430(&trailEnd, 2, &D_800B1C58_stripTextures[p->trailTexture * 8], p->trailWidth);
        }
    }
}
