#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);
extern void Gimmick_SwapModel_80090F34(s16, s16, s16, s32);

s32 TouchSwitch_Update_800905E0(SpawnEntry *arg0) {
    RoomObj *temp;
    s16 val;

    temp = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (arg0->state == 0 && temp->contact >= 0) {
        Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        arg0->state = 1;
        temp->flags |= 0x8000;
        val = arg0->unk10;
        Gimmick_SwapModel_80090F34(temp->model, val, val, 0);
    }
    return 0;
}
