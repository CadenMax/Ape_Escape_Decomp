#include "ctx.h"
#include "roomobj.h"
#include "roommodel.h"
#include "collision.h"

// Module-local collision owner at 0x8013DCE0 (in the module's data); its shape starts at +0x24 like the
// player's and the monkeys' (include/collision.h).
typedef struct {
    u8 pad0[0x24];
    CollisionShape shape;   // 0x24
    u8 pad5C[4];
    s16 unk60;                          // probably a facing vector like Player.dir / FinalGetBoss.dir at owner +0x60 (vx 0x1000, vy/vz 0); nothing in this module or the collision code reads it
    s16 unk62;
    s16 unk64;
} Unk8013DCE0;

extern Unk8013DCE0 D_8013DCE0_bobbingBody;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Collision_Set_80071EA4(s32, CollisionShape *, Unk8013DCE0 *);

// Init: puts a type-3 body (radius 0x40, height 0x100) on room model unkC and keeps its y in unkE.
s32 Gimmick_BobbingBodyInit_8013D8F8(SpawnEntry *spawn) {
    Unk8013DCE0 *d = &D_8013DCE0_bobbingBody;

    d->shape.radius = 0x40;
    d->shape.height = 0x100;
    d->shape.moveX = 0;
    d->shape.moveY = 0;
    d->shape.moveZ = 0;
    d->shape.attack = 0;
    d->shape.flags = 0;
    d->unk60 = 0x1000;
    d->unk62 = 0;
    d->unk64 = 0;
    d->shape.x = D_800B4E24_roomModels[spawn->unkC].posX;
    d->shape.y = D_800B4E24_roomModels[spawn->unkC].posY;
    d->shape.z = D_800B4E24_roomModels[spawn->unkC].posZ;
    Collision_Set_80071EA4(3, &d->shape, d);
    spawn->state = 0;
    spawn->unk6 = 0;
    spawn->unkA = 0;
    spawn->unkE = d->shape.y;
    return 0;
}
