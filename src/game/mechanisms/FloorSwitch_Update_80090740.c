#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Mechanism_SwapModel_80090F34(s16, s16, s16, s32);
extern s32 Mechanism_BoxOccupied_80090834(s32, RoomObj *);

s32 FloorSwitch_Update_80090740(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // state 0 up, 1 pressed; unkC is triggered on press and again on release, unk10/unkE are the pressed/up meshes
    switch (e->state) {
    case 0:
        if (Mechanism_BoxOccupied_80090834(1, obj) != 0) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 1;
            Sound_PlaySEAt_80087AF8(0x75, obj);
            Mechanism_SwapModel_80090F34(obj->model, e->unk10, e->unkE, e->unk10);
        }
        break;
    case 1:
        if (Mechanism_BoxOccupied_80090834(1, obj) == 0) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 0;
            Mechanism_SwapModel_80090F34(obj->model, e->unkE, e->unkE, e->unk10);
        }
        break;
    }

    return 0;
}
