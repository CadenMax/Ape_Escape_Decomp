#include "ctx.h"
#include "player.h"
#include "monkey.h"

typedef struct Eff {
    s32 x;                              // 0x00 CollisionShape.x
    s32 y;                              // 0x04 CollisionShape.y
    s32 z;                              // 0x08 CollisionShape.z
    u8 padC[0xC];
    SVECTOR unk18;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern Player D_800EC2A0_player;
extern Monkey D_800E55C0_monkeys[8];

extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

// Adds a collision shape of `kind` (0xE/0xF), radius 0x200, at monkey idx, or at every state-4 monkey when idx < 0,
// hit-tested against Spike. The else branch indexes the array directly: an `m` local flips v0/v1.
// Collision_UpdateAttack runs kinds 0xE/0xF without damage: it only stamps contact 0xE0000000 / 0xF0000000 on the
// body they touch. RaceGoalUpdate passes 0xF (all monkeys) once Spike reaches the goal box and 0xE (one
// monkey) once a monkey in state 4 reaches it first.
s32 BuzzAttack_AddMonkeyHitShapes_8013D290(s32 kind, s32 idx) {
    SVECTOR dir;
    Eff *e;
    Monkey *m;
    s32 i;

    dir.vx = 0x1000;
    dir.vz = 0;
    dir.vy = 0;

    if (idx < 0) {
        for (i = 0; i < 8; i++) {
            m = &D_800E55C0_monkeys[i];
            if (m->state == 4) {
                e = Collision_AllocShape_80072280();
                if (e != 0) {
                    e->unk18 = dir;
                    e->x = m->posX;
                    e->y = m->posY;
                    e->z = m->posZ;
                    e->radius = 0x200;
                    e->unk24 = 0;
                    e->flags = 0;
                    Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
                }
            }
        }
    } else {
        e = Collision_AllocShape_80072280();
        if (e != 0) {
            e->unk18 = dir;
            e->x = D_800E55C0_monkeys[idx].posX;
            e->y = D_800E55C0_monkeys[idx].posY;
            e->z = D_800E55C0_monkeys[idx].posZ;
            e->radius = 0x200;
            e->unk24 = 0;
            e->flags = 0;
            Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
        }
    }

    return 0;
}
