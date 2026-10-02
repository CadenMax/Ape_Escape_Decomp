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
    s16 unk60;                          // probably a facing vector like Player.dir at owner +0x60 (set 0x1000/0/0 by the init); not read here
    s16 unk62;
    s16 unk64;
} Unk8013DCE0;

typedef struct {
    s32 x, y, z;
} Pos;

typedef struct {
    u8 pad0[0x24];
    Pos pos;
} StructF5170;

extern Unk8013DCE0 D_8013DCE0_bobbingBody;
extern StructF5170 D_800F5170_captureModel;
extern RoomModel *D_800B4E24_roomModels;

extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);
extern void Collision_Remove_80072078(CollisionShape *);

// Update: a floating body on room model unkC bobs up and down 0x100 around its start height (unkE); when a type-8 attack shape hits it
// (contact >> 28), triggers entry unk8, removes the body and hides the model. The capture model follows it.
s32 Gimmick_BobbingBodyUpdate_8013D9D4(SpawnEntry *spawn) {
    StructF5170 *c = &D_800F5170_captureModel;
    Unk8013DCE0 *d = &D_8013DCE0_bobbingBody;

    c->pos.x = d->shape.x;
    c->pos.y = d->shape.y;
    c->pos.z = d->shape.z;
    if (spawn->state == 0) {
        if (((u32)d->shape.contact >> 28) == 8) {
            Gimmick_Trigger_8008FD10(spawn->unk8, spawn);
            Collision_Remove_80072078(&d->shape);
            D_800B4E24_roomModels[spawn->unkC].areaMask = 0;
            spawn->state = 1;
        } else {
            if (spawn->unkA == 0) {
                spawn->unk6 += 4;
                if (spawn->unk6 > 0x100) {
                    spawn->unk6 = 0x100;
                    spawn->unkA = 1;
                }
            } else {
                spawn->unk6 -= 4;
                if (spawn->unk6 < -0x100) {
                    spawn->unk6 = -0x100;
                    spawn->unkA = 0;
                }
            }
            D_8013DCE0_bobbingBody.shape.y = spawn->unkE + spawn->unk6;
            D_800B4E24_roomModels[spawn->unkC].posY = D_8013DCE0_bobbingBody.shape.y;
        }
    }
    return 0;
}
