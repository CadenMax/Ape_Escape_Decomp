#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 RoomObj_Kind13Index_80088A84(void);

s32 SpecterLand_RideGetNode_8013FA8C(void **arg0, void **arg1) {
    RoomObj *e;
    s16 t;

    e = &D_800EC410_game.roomObjs[RoomObj_Kind13Index_80088A84()];
    if (((u8)e->kind) != 0xD) {
        return 0;
    }
    t = e->unk22;
    if (t < 0) {
        return 0;
    }
    *arg0 = (u8 *)D_800EC410_game.pathNodes + t * 0x10;
    *arg1 = &e->unk32;
    return 1;
}
