#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Msg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // 0x06 frames counted up in state 0
    s16 delay;                          // 0x08 frames before the model is shown and the box set to mode 2
    s16 chunkIdx;                       // 0x0A index into D_801414C8_boxChunks, the record given to Effect_SpawnChunks_80070310
    s16 unkC;                           // probably a path step: chunks spawn when the box's unk32 (path step counter for kinds 2/8/12/14, roomobj.h) equals unkC*2+1
} Msg;

typedef struct Anim {
    s8 pad0[0xC]; // 0x00
} Anim;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Anim D_801414C8_boxChunks[];

extern void Effect_SpawnChunks_80070310(RoomObj *, Anim *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Update paired with Gimmick_DelayedAppearInit_80140E68. After delay frames it shows the model and sets box mode 2 (state 1). Then, whenever the box's unk32 equals unkC*2+1, it spawns Effect_SpawnChunks(D_801414C8_boxChunks[chunkIdx]) with SE 0x4D and 0x5F.
s32 Gimmick_DelayedAppearUpdate_80140ED4(Msg *self) {
    Msg *msg;
    RoomObj *obj;
    s16 model;
    u16 timer;

    msg = self;
    obj = &D_800EC410_game.roomObjs[msg->roomObj];
    switch (msg->state) {
    case 0:
        timer = msg->timer + 1;
        msg->timer = timer;
        if (msg->delay < (s16)timer) {
            msg->state = 1;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        break;
    case 1:
        if (obj->unk32 == ((msg->unkC * 2) + 1)) {
            Effect_SpawnChunks_80070310(obj, &D_801414C8_boxChunks[msg->chunkIdx]);
            Sound_PlaySEAt_80087AF8(0x4D, obj);
            Sound_PlaySEAt_80087AF8(0x5F, obj);
        }
        break;
    }
    return 0;
}
