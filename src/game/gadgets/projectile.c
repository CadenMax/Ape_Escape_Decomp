// projectile.c: the projectile pool (D_800F5440_projectiles, 32 entries), 0x80084B30-0x800852FC,
// Projectiles_Init .. Projectiles_Move in address order. One of the developers' original files,
// recovered from the link layout: nop padding closes the text on both sides (2 words after
// Save_CountCoins, 1 before PlayerShots_Clear at 0x80085300; build/tu-map/main.tsv).
#include "ctx.h"

// A collision shape as this file fills it (Collision_AllocShape_80072280). include/collision.h's
// CollisionShape has the same layout (these are its first 0x30 bytes), but it keeps +0x18 as pad18 (no SVECTOR to assign the
// direction to) and contact as s32, while this code shifts contact unsigned (srl).
typedef struct AttackShape {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;                      // set to the projectile's unit direction here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;                          // CollisionShape.attack
    s16 flags;                          // CollisionShape.flags (collision flags)
    s16 node;                           // CollisionShape.node (node index)
    s16 life;                           // CollisionShape.life (attack life)
    u32 contact;                        // CollisionShape.contact ((hitter type << 28) | node)
} AttackShape;

// A projectile: D_800F5440_projectiles[32], 0x34 bytes each.
typedef struct Projectile {
    u8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    u8 flags;                           // low nibble motion (1 = gravity added to velY); & 0x60 surface response (0 = step back and end, 0x20 = velY * -7/8, else velY / -2 and velX/velZ halved); 0x10 trail on (Projectile_SetTrail)
    u8 life;                            // frames left; 0 ends the projectile with reason 2
    u8 unk3;
    void (*onEnd)(struct Projectile *, s32); // end callback (p, reason): 0 hit (contact 6 or 0xB), 1 room surface (contact 0xA, written by Collision_UpdateAttack after Collision_QuerySurface), 2 life ran out
    s32 owner;                          // collision owner of the projectile's shape
    AttackShape *shape;                 // this frame's collision shape (Collision_AllocShape), 0 after Projectile_End
    SVECTOR *pos;                       // position vector passed to Projectile_Set (the player shot's or enemy shot's own position), moved by the velocity each frame
    SVECTOR dir;                        // unit direction of the velocity, copied into the collision shape
    s16 velX;                           // velocity
    s16 velY;                           // velocity
    s16 velZ;                           // velocity
    s8 gravity;                         // added to velY each frame in motion mode 1 (y grows down); after a surface bounce, velY above -gravity ends the projectile
    u8 trailTexture;                    // trail strip texture: index into D_800B1C58_stripTextures (8-byte entries)
    u8 trailWidth;                      // trail strip width (Effect_DrawStrip's k)
    u8 trailLength;                     // trail length: the strip runs from pos back along -dir * trailLength >> 8
    u8 hitSE;                           // SE played at pos when the projectile ends with reason 0 (a hit, contact 6 or 0xB); 0xFF = none (Projectile_HitEffect)
    u8 surfaceSE;                       // SE played at pos when the projectile ends with reason 1 (a room-surface contact, 0xA); 0xFF = none (Projectile_HitEffect)
    u16 area;                           // last Room_AreaAt result; entering area kind (>> 12) 1 (water, as in Player_UpdateWaterEffects) spawns effect 0x100 at the surface, plays SE 0x72 and halves the velocity
    s16 unk2A;                          // copied to the collision shape's unk24 (1 by default)
    s16 collFlags;                      // copied into the collision shape's flags each frame
    s16 unk2E;
    s16 radius;                         // collision radius (0x40 by default)
    s16 endEffect;                      // Effect_Spawn id at pos when the projectile ends with reason 0 or 1 (Projectile_HitEffect; Projectile_SetHitEffect's first argument)
} Projectile;

// A trail style: D_800B2A10_trailStyles[], 3 bytes each (Projectile_SetTrail_80084C44).
typedef struct TrailStyle {
    u8 texture;                         // strip texture index (Projectile.trailTexture); D_800B2A10_trailStyles entry
    u8 width;                           // strip width (Projectile.trailWidth); D_800B2A10_trailStyles entry
    u8 length;                          // trail length (Projectile.trailLength); D_800B2A10_trailStyles entry
} TrailStyle;

// The area box Room_AreaAt_80079858 leaves in the scratchpad at 0x1F8003D4.
typedef struct ScratchAreaBox {
    u8 unk0[0xA];
    u16 y;                              // area box y (its base; y grows down)
    u8 unkC[4];
    u16 sizeY;                          // area box sizeY
} ScratchAreaBox;

extern Projectile D_800F5440_projectiles[32];
extern TrailStyle D_800B2A10_trailStyles[];
extern u8 D_800B1C58_stripTextures[];

extern void PlayerShots_Clear_80085300(void);
extern void PlayerShots_Update_800857CC(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_PlaySEAt_80087AF8(s32, SVECTOR *);
extern void Effect_Spawn_80069918(s32, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void memset(void *, s32, s32);
extern void VectorNormalSS(void *, void *);
extern AttackShape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, u8 *, s32);

void Projectiles_Move_80084D64(void);

void Projectiles_Init_80084B30(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_800F5440_projectiles[i].state = 0;
    }
    PlayerShots_Clear_80085300();
}

void Projectiles_UpdateAll_80084B70(void) {
    Projectiles_Move_80084D64();
    PlayerShots_Update_800857CC();
}

Projectile *Projectile_Alloc_80084B98(void) {
    s32 i;
    Projectile *p;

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

void Projectile_Set_80084C18(unsigned char *a0, int a1, unsigned short *a2, unsigned char a3) {
    a0[1] = a3;
    *(int *)(a0 + 0x10) = a1;
    *(unsigned short *)(a0 + 0x1C) = a2[0];
    *(unsigned short *)(a0 + 0x1E) = a2[1];
    *(unsigned short *)(a0 + 0x20) = a2[2];
}

void Projectile_SetTrail_80084C44(Projectile *p, s32 trail) {
    p->flags |= 0x10;
    p->trailTexture = D_800B2A10_trailStyles[trail].texture;
    p->trailWidth = D_800B2A10_trailStyles[trail].width;
    p->trailLength = D_800B2A10_trailStyles[trail].length;
}

void Projectile_SetLife_80084C88(char *a0, char a1)
{
    a0[2] = a1;
}

void Projectile_End_80084C90(Projectile *p, s32 reason) {
    if (p->onEnd != 0) {
        p->onEnd(p, reason);
    }
    p->state = 1;
    p->shape = 0;
}

void Projectile_HitEffect_80084CD4(Projectile *p, s32 reason) {
    if (reason != 2) {
        Effect_Spawn_80069918(p->endEffect, p->pos);
        if (reason == 0) {
            if (p->hitSE != 0xFF) {
                Sound_PlaySEAt_80087AF8(p->hitSE, p->pos);
            }
        } else {
            if (p->surfaceSE != 0xFF) {
                Sound_PlaySEAt_80087AF8(p->surfaceSE, p->pos);
            }
        }
    }
}

void Projectile_SetHitEffect_80084D48(char *a0, short a1, char a2, char a3) {
    *(void **)(a0 + 4) = (void *)Projectile_HitEffect_80084CD4;
    *(short *)(a0 + 0x32) = a1;
    *(char *)(a0 + 0x26) = a2;
    *(char *)(a0 + 0x27) = a3;
}

void Projectiles_Move_80084D64(void) {
    SVECTOR splash;
    SVECTOR tmp;
    SVECTOR trailEnd;
    SVECTOR prevPos;
    ScratchAreaBox *sc;
    Projectile *p;
    SVECTOR *pos;
    s32 i;
    s32 type;
    s32 mode;
    s32 kind;
    u16 res;

    i = 0;
    sc = (ScratchAreaBox *)0x1F8003D4;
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
