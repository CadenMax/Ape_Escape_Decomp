#include "ctx.h"
#include "player.h"

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;
    s16 x;
    s16 y;
    s16 z;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // Sound_PlayLooped handle of the SE 0xB2 loop
    s16 waitFrames;                     // frames state 0 lasts (state 1 once timer passes it); random 0-7 x 30, re-rolled when state 3 ends
} Ent;

typedef struct {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;                      // the unit vector from the geyser base to Spike (:90-96); nothing reads it during the eruption, which pushes Spike without it, so it looks write-only (seen in PCSX-Redux, in-game tests round 14) (include/collision.h leaves +0x18 as pad18)
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Obj;

extern u16 D_800AE9D0_rand1;
extern Player D_800EC2A0_player;
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern u32 SquareRoot0(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

s32 Mechanism_GeyserUpdate_801409B0(Ent *ent) {
    SVECTOR pos;
    SVECTOR dir;
    s32 i;
    s32 dx;
    s32 dz;
    s16 y;
    Obj *obj;

    switch (ent->state) {
    case 0:
        ent->timer++;
        if (ent->waitFrames < ent->timer) {
            ent->timer = 0;
            ent->state = 1;
        }
        break;
    case 1:
        ent->timer++;
        if (ent->timer >= 0x15) {
            ent->timer = 0;
            ent->state = 2;
            ent->loopSE = Sound_PlayLooped_800879B8(1, 0xB2);
        }
        pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        pos.vy = ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20);
        pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        Effect_Spawn_80069918(5, &pos);
        break;
    case 2:
        ent->timer++;
        if (ent->timer >= 0xD) {
            ent->state = 3;
            break;
        }
        Sound_SetSEPosVolume_80087C0C(0xB2, ent->loopSE, 0x1000, &ent->x);
        for (i = 0; i < ent->timer; i++) {
            pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            pos.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &pos);
        }
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (SquareRoot0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                dir.vx = D_800EC2A0_player.posX - ent->x;
                dir.vy = D_800EC2A0_player.posY - ent->y;
                dir.vz = D_800EC2A0_player.posZ - ent->z;
                VectorNormalSS(&dir, &dir);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = dir;
                    obj->x = ent->x;
                    obj->y = ent->y;
                    obj->z = ent->z;
                    obj->radius = 0x80;
                    obj->unk24 = 1;
                    obj->flags = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    case 3:
        ent->timer -= 2;
        if (ent->timer < 0) {
            ent->timer = 0;
            ent->state = 0;
            ent->waitFrames = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) * 30;
            Sound_StopSE_80088144(0xB2, ent->loopSE);
            break;
        }
        Sound_SetSEPosVolume_80087C0C(0xB2, ent->loopSE, 0x1000, &ent->x);
        for (i = 0; i < ent->timer; i++) {
            pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            pos.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &pos);
        }
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (SquareRoot0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                dir.vx = D_800EC2A0_player.posX - ent->x;
                dir.vy = D_800EC2A0_player.posY - ent->y;
                dir.vz = D_800EC2A0_player.posZ - ent->z;
                VectorNormalSS(&dir, &dir);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = dir;
                    obj->x = ent->x;
                    obj->y = D_800EC2A0_player.posY;
                    obj->z = ent->z;
                    obj->radius = 0xC4;
                    obj->unk24 = 1;
                    obj->flags = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    }
    return 0;
}
