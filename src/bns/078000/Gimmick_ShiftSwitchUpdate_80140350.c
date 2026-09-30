#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_SwitchSetModel_80140404(s16, s16, s16, s16);
extern void Gimmick_SwitchOffsetPos_80140454(SpawnEntry *, RoomObj *, s32);

s32 Gimmick_ShiftSwitchUpdate_80140350(SpawnEntry *arg0) {
    RoomObj *temp_s0;
    s16 temp;

    temp_s0 = &D_800EC410_game.roomObjs[arg0->roomObj];
    if ((arg0->state == 0) && (temp_s0->contact >= 0)) {
        Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        arg0->state = 1;
        Gimmick_SwitchOffsetPos_80140454(arg0, temp_s0, 0x100);
        Sound_PlaySEAt_80087AF8(0x75, temp_s0);
        temp = arg0->unk10;
        Gimmick_SwitchSetModel_80140404(temp_s0->model, temp, arg0->unkE, temp);
    }
    return 0;
}
