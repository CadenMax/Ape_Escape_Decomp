#include "ctx.h"
#include "player.h"
#include "monkey.h"

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

extern Player D_800EC2A0_player;
extern Monkey D_800E55C0_monkeys[8];

extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

// Adds a collision shape of `kind` (0xE/0xF) at monkey idx, or at every active monkey when idx < 0,
// hit-tested against Spike. The else branch indexes the array directly: an `m` local flips v0/v1.
// Collision_UpdateAttack runs kinds 0xE/0xF without damage: it only stamps contact 0xE0000000 / 0xF0000000 on the
// body they touch (0xF after Spike wins, 0xE on the monkey that won). Probably tells the bodies the race result.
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
                    e->unk0 = m->posX;
                    e->unk4 = m->posY;
                    e->unk8 = m->posZ;
                    e->unk20 = 0x200;
                    e->unk24 = 0;
                    e->unk26 = 0;
                    Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
                }
            }
        }
    } else {
        e = Collision_AllocShape_80072280();
        if (e != 0) {
            e->unk18 = dir;
            e->unk0 = D_800E55C0_monkeys[idx].posX;
            e->unk4 = D_800E55C0_monkeys[idx].posY;
            e->unk8 = D_800E55C0_monkeys[idx].posZ;
            e->unk20 = 0x200;
            e->unk24 = 0;
            e->unk26 = 0;
            Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
        }
    }
    return 0;
}
