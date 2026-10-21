#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

extern s32 Training_IsDone_800979C0(s32);

// Room 0x5A (SELECT3) update: once training unk8 is done, standing on the object starts it moving along its path (flags mode 2) and pins Spike to the spot (unk14 / unk16 keep his x / z).
s32 TimeStation_TrainingPadUpdate_8013E178(Mechanism *spawn) {
    RoomObj *obj;
    s32 idx;
    Player *player;

    idx = spawn->roomObj;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (spawn->state) {
    case 0:
        player = &D_800EC2A0_player;
        if (player->floorObj == idx && Training_IsDone_800979C0(spawn->unk8) && spawn->unk6 == 0) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            spawn->state = 1;
            spawn->unk6 = 1;
            spawn->unk14 = player->posX;
            spawn->unk16 = player->posZ;
        }
        break;
    case 1:
        D_800EC2A0_player.posX = spawn->unk14;
        D_800EC2A0_player.posZ = spawn->unk16;
        D_800EC2A0_player.moveZ = 0;
        D_800EC2A0_player.moveX = 0;
        break;
    }

    return 0;
}
