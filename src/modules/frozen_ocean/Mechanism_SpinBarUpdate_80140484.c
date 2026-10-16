#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct XZ {
    s16 x;
    s16 z;
} XZ;

typedef struct Spawn {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    u8 padC[0xC];
    SVECTOR unk18;                      // the unit vector from the bar's closest point (Math_PointToLineXZ's foot point) to Spike (:129-135; the header leaves +0x18 as pad18)
    s16 radius;                         // CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Spawn;

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // bar angle (4096 = 360 deg), + speed per frame, wrapped to 0..0x1000
    s16 initY;                          // the model's posY at init; SpinBar never reads it (Mechanism_CountMoveUpdate_801400C4 reads an entry's unk8 as the base y of the model it carries)
    s16 speed;                          // angle step per frame; 0 = stopped (breaks into debris); wound down by the HitBreak entry
    s16 model;                          // index into D_800B4E24_roomModels (the bar's model); < 0 = no update
    s16 hitRadius;                      // hit when Spike's perpendicular XZ distance from the bar's line is below this; also the hit shape's radius
    s16 length;                         // bar length: the two debris points are the centre +- (length/2) along the angle; no hit when Spike's foot point is more than length (not length/2) from the centre
    s16 unk12;
    s16 loopSEB1;                       // Sound_PlayLooped handle of the SE 0xB1 loop (holds 0 when the bar starts stopped: Init copies speed here first)
    s16 loopSEB2;                       // Sound_PlayLooped handle of the SE 0xB2 loop
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void Effect_Break_8006AAC0(SVECTOR *, s32, s32);
extern void Camera_SetAllZonesPersistent_8004BD2C(void);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void RotMatrixZYX(SVECTOR *, s32);
extern u32 Math_PointToLineXZ_800934D8(XZ *, XZ *, s16, VECTOR *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern Spawn *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Spawn *, s32);

// In room 0x1D this is entry 5, which the HitBreak machine (entry 4, targetEntry = 5) winds down when broken
// (in-game record, verified.tsv 8013FD2C); it is the "Propeller" of the letter text at PAL .bin 0x2A7508, a long
// blade on a hub around the column that slows and breaks apart once the machine breaks (seen in PCSX-Redux, in-game tests round 14). Its bar hits Spike through Collision_Set(6, ...).
s32 Mechanism_SpinBarUpdate_80140484(Ctrl *c) {
    SVECTOR v;
    VECTOR w;
    XZ a;
    XZ b;
    RoomObj *obj;
    RoomModel *node;
    Spawn *sp;
    s32 dx, dz;
    u32 r;

    if (c->model < 0) {
        return 0;
    }
    if (c->state != 0) {
        return 0;
    }
    obj = &D_800EC410_game.roomObjs[c->roomObj];
    if (c->speed == 0) {
        Sound_StopSE_80088144(0xB1, c->loopSEB1);
        Sound_StopSE_80088144(0xB2, c->loopSEB2);
        Sound_PlaySE_800878D0(0xB3);
        Sound_PlaySE_800878D0(0xB4);
        obj->flags |= 0x8000;
        c->state = 1;
        D_800B4E24_roomModels[c->model].areaMask = 0;
        dx = c->length / 2 * rsin(c->angle) / 4096;
        dz = c->length / 2 * rcos(c->angle) / 4096;
        v.vx = D_800B4E24_roomModels[c->model].posX + dx;
        v.vz = D_800B4E24_roomModels[c->model].posZ + dz;
        v.vy = D_800B4E24_roomModels[c->model].posY;
        Effect_Break_8006AAC0(&v, c->model, 1);
        v.vx = D_800B4E24_roomModels[c->model].posX - dx;
        v.vz = D_800B4E24_roomModels[c->model].posZ - dz;
        Effect_Break_8006AAC0(&v, c->model, 1);
        Camera_SetAllZonesPersistent_8004BD2C();
        return 0;
    }
    Sound_SetSEPosVolume_80087C0C(0xB1, c->loopSEB1, 0x1800, obj);
    Sound_SetSEPosVolume_80087C0C(0xB2, c->loopSEB2, 0x1800, obj);
    if (c->speed > 0) {
        obj->unk2C = -0x1000 / c->speed;
    } else {
        obj->unk2C = 0;
    }
    c->angle += c->speed;
    if (c->angle > 0x1000) {
        c->angle -= 0x1000;
    } else if (c->angle < 0) {
        c->angle += 0x1000;
    }
    v.vz = 0;
    v.vx = 0;
    v.vy = c->angle;
    RotMatrixZYX(&v, D_800B4E24_roomModels[c->model].rotOrMtx);
    node = (RoomModel *)((c->model << 5) + (u32)D_800B4E24_roomModels);
    if (node->posY < D_800EC2A0_player.posY - D_800EC2A0_player.height) {
        return 0;
    }
    if (D_800EC2A0_player.posY < node->posY) {
        return 0;
    }
    a.x = node->posX;
    a.z = D_800B4E24_roomModels[c->model].posZ;
    b.x = D_800EC2A0_player.posX;
    b.z = D_800EC2A0_player.posZ;
    r = Math_PointToLineXZ_800934D8(&a, &b, -c->angle, &w);
    if (c->length < r) {
        return 0;
    }
    if (w.vz < c->hitRadius) {
        v.vy = 0;
        v.vx = D_800EC2A0_player.posX - w.vx;
        v.vz = D_800EC2A0_player.posZ - w.vy;
        VectorNormalSS(&v, &v);
        sp = Collision_AllocShape_80072280();
        if (sp != 0) {
            sp->unk18 = v;
            sp->x = w.vx;
            sp->y = D_800B4E24_roomModels[c->model].posY;
            sp->z = w.vy;
            sp->radius = c->hitRadius;
            sp->unk24 = 1;
            sp->flags = 0x202;
            Collision_Set_80071EA4(6, sp, 0);
        }
    }
    return 0;
}
