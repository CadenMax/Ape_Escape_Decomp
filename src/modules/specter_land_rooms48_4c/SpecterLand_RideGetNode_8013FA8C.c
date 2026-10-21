#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 RoomObj_Kind13Index_80088A84(void);

s32 SpecterLand_RideGetNode_8013FA8C(void **outNode, void **arg1) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[RoomObj_Kind13Index_80088A84()];
    if (((u8)obj->kind) != 0xD) {
        return 0;
    }

    idx = obj->unk22;
    if (idx < 0) {
        return 0;
    }

    *outNode = (u8 *)D_800EC410_game.pathNodes + idx * 0x10;
    *arg1 = &obj->unk32;
    return 1;
}
