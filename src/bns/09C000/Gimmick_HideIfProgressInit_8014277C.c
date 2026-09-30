#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_HideIfProgressInit_8014277C(SpawnEntry *arg0) {
    RoomObj *temp;

    if (Save_ProgressByte_8009648C(5) == 5) {
        temp = &D_800EC410_game.roomObjs[arg0->roomObj];
        temp->flags |= 0x8000;
        if (temp->model >= 0) {
            D_800B4E24_roomModels[temp->model].areaMask = 0;
        }
    }
    return 0;
}
