#include "ctx.h"
#include "player.h"
#include "roommodel.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008A9FC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Struct8008A9FC;

extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008A9FC *);

// D_800B3404_roomObjHandlers[10] room-object handler: carries riders by the move since last frame (x/y/z - baseX/Y/Z), copies the unk2A-2E facing to Spike while he stands on it, then syncs the model and base.
s32 RoomObjKind0A_External_8008A9FC(Struct8008A9FC *obj, s16 id) {
    Vec3s16 move;

    move.x = obj->unk0 - obj->unk24;
    move.y = obj->unk2 - obj->unk26;
    move.z = obj->unk4 - obj->unk28;
    RoomObj_MoveRiders_8008AB4C(obj, &move, id);
    if (D_800EC2F8_playerFloorObj == id) {
        if ((obj->unk2A != 0) || (obj->unk2C != 0) || (obj->unk2E != 0)) {
            D_800EC2A0_player.dir.vx = obj->unk2A;
            D_800EC2A0_player.dir.vy = obj->unk2C;
            D_800EC2A0_player.dir.vz = obj->unk2E;
        }
    }
    if (obj->unkE >= 0) {
        D_800B4E24_roomModels[obj->unkE].posX = obj->unk0;
        D_800B4E24_roomModels[obj->unkE].posY = obj->unk2;
        D_800B4E24_roomModels[obj->unkE].posZ = obj->unk4;
    }
    obj->unk24 = obj->unk0;
    obj->unk26 = obj->unk2;
    obj->unk28 = obj->unk4;
    obj->unk20 = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}
