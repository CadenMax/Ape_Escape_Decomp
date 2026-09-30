#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Msg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
} Msg;

typedef struct Anim {
    /* 0x00 */ s8 pad0[0xC];
} Anim;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Anim D_801414C8_boxChunks[];

extern void Effect_SpawnChunks_80070310(RoomObj *, Anim *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Update paired with Gimmick_DelayedAppearInit_80140E68. After unk8 frames it shows the model and sets box mode 2 (state 1). Then, whenever the box's unk32 equals unkC*2+1, it spawns Effect_SpawnChunks(D_801414C8_boxChunks[unkA]) with SE 0x4D and 0x5F.
s32 Gimmick_DelayedAppearUpdate_80140ED4(Msg *self) {
    Msg *msg;
    RoomObj *obj;
    s16 model;
    u16 timer;

    msg = self;
    obj = &D_800EC410_game.roomObjs[msg->unk4];
    switch (msg->unk2) {
    case 0:
        timer = msg->unk6 + 1;
        msg->unk6 = timer;
        if (msg->unk8 < (s16)timer) {
            msg->unk2 = 1;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        break;
    case 1:
        if (obj->unk32 == ((msg->unkC * 2) + 1)) {
            Effect_SpawnChunks_80070310(obj, &D_801414C8_boxChunks[msg->unkA]);
            Sound_PlaySEAt_80087AF8(0x4D, obj);
            Sound_PlaySEAt_80087AF8(0x5F, obj);
        }
        break;
    }
    return 0;
}
