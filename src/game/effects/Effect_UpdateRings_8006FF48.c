#include "ctx.h"

typedef struct Obj {
    s32 x;                              // 0x00 (CollisionShape.x)
    s32 y;                              // 0x04 (CollisionShape.y)
    s32 z;                              // 0x08 (CollisionShape.z)
    u8 padC[0x20 - 0xC];
    s16 radius;                         // 0x20 (CollisionShape.radius)
    s16 height;                         // 0x22 (CollisionShape.height)
    s16 unk24;
    s16 flags;                          // 0x26 (CollisionShape.flags)
    s32 unk28;
    s32 contact;                        // 0x2C (CollisionShape.contact)
} Obj;

typedef struct Eff {
    s16 x;                              // 0x00 ring centre (Effect_DrawRing_8006FA70's x)
    s16 y;                              // 0x02
    s16 z;                              // 0x04
    s16 unk6;
    s16 r1Z;                            // 0x08 local z of every r1-radius vertex (the r2 vertices get z 0)
    s16 cx;                             // 0x0A
    s16 cy;                             // 0x0C
    s16 unkE;
    s16 r1;                             // 0x10 radius of the cx/cy-offset vertices
    s16 r2;                             // 0x12 second radius
    s16 angle;                          // 0x14 rotation passed to RotMatrixZ (* 7 / 8 per frame)
    s16 unk16;
    s32 unk18;
    s32 color;                          // 0x1C FT4 colour word (Ring.color); colorStep is subtracted from it every frame
    u8 pad20[0x40 - 0x20];
    s32 colorStep;                      // 0x40 subtracted from color every frame
    s16 r1ZStep;                        // 0x44 added to r1Z every frame, * 7 / 8 per frame
    s16 r1Step;                         // 0x46 added to r1 every frame, * 15 / 16 per frame
    s16 r2Step;                         // 0x48 added to r2 every frame, * 15 / 16 per frame
    u8 life;                            // 0x4A frames left, 0 = free slot
    u8 addShape;                        // 0x4B nonzero: register a type-0x10 collision shape each frame; set 0 once the shape's contact >> 28 is 6 (attack node type)
    u16 unk4C;
    u8 delay;                           // 0x4E frames before the ring starts (counts down, ring not updated meanwhile)
    u8 unk4F;
    Obj *shape;                         // 0x50 the type-0x10 collision shape (Collision_AllocShape_80072280)
} Eff;

extern Eff D_800BAFC0_rings[16];
extern void Effect_DrawRing_8006FA70(Eff *);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);

// Updates the 16 D_800BAFC0_rings rings (delay, life, radii, colour) and draws them with Effect_DrawRing_8006FA70; a ring can register a type-0x10 collision shape. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdateRings_8006FF48(void) {
    s32 i;
    Eff *p;
    Obj *o;
    s16 d;
    s16 r;

    i = 15;
    p = D_800BAFC0_rings;
    for (; i >= 0; i--, p++) {
        if (p->life == 0) continue;

        if (p->delay != 0) {
            p->delay--;
            continue;
        }

        p->life--;
        Effect_DrawRing_8006FA70(p);
        p->color -= p->colorStep;
        p->r1Z += p->r1ZStep;
        p->r1 += p->r1Step;
        p->r2 += p->r2Step;
        p->angle = p->angle * 7 / 8;
        p->r1ZStep = p->r1ZStep * 7 / 8;
        p->r1Step = p->r1Step * 15 / 16;
        p->r2Step = p->r2Step * 15 / 16;

        if (p->shape != 0 && ((u32)p->shape->contact >> 28) == 6) {
            p->addShape = 0;
            continue;
        }

        if (p->addShape == 0) continue;
        o = Collision_AllocShape_80072280();
        p->shape = o;

        if (o == 0) continue;
        d = p->r1 - p->r2;
        r = d < 0 ? -d : d;
        if (r > 0x48) r -= 0x40;
        o->x = p->x;
        p->shape->y = p->y;
        p->shape->z = p->z;
        p->shape->radius = (p->r1 + p->r2) / 2;
        p->shape->height = r;
        p->shape->unk24 = p->unk4C | 1;
        p->shape->flags = 0x200;
        Collision_Set_80071EA4(0x10, p->shape, 0);
    }
}
